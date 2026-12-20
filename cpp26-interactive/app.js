(async () => {
  'use strict';
  const $ = id => document.getElementById(id);
  const course = globalThis.CppCourse;
  const lessons = course.chapters.flatMap((chapter, chapterIndex) => chapter.lessons.map((lesson, lessonIndex) => ({
    ...lesson, chapter, ...CppLearning.lessonAddress(chapterIndex, lessonIndex)
  })));
  const lessonsById = new Map(lessons.map(lesson => [lesson.id, lesson]));
  const lessonsByHash = new Map(lessons.map(lesson => [lesson.hash, lesson]));
  const goToLesson = id => {
    const lesson = lessonsById.get(id);
    if (lesson) location.hash = lesson.hash;
  };
  const escape = text => String(text).replace(/[&<>"']/g, c => ({ '&':'&amp;', '<':'&lt;', '>':'&gt;', '"':'&quot;', "'":'&#39;' }[c]));
  const storageKey = 'cpp26-learning-v1';
  const studyStore = CppStudy.createStore(() => localStorage,storageKey,lessons);
  function readStudy() {
    try { return studyStore.read(); } catch { return null; }
  }
  const saved = readStudy() ?? {};
  let completed = new Set(saved.completed ?? []);
  let drafts = CppDrafts.migrate(saved.drafts ?? {},lessons);
  let answers = saved.answers ?? {};
  let learningPath = CppLearning.routes(course).some(route => route.id === saved.learningPath) ? saved.learningPath : 'all';
  let current, stepIndex = 0, controller = null, runNumber = 0, toastTimer;
  let lastRunSnapshot = null;
  let challengeController = null, challengeNumber = 0;
  let lastReset = null;
  let experimentFocused = false;
  let diagnosticFocus = null;
  const failedWrites = new Set();
  const state = () => ({ completed:[...completed], drafts, answers, last:current?.id, dark:document.body.classList.contains('dark'), autoSyntax:$('auto-syntax').checked, autoSyntaxPreferenceVersion:1, learningPath });
  function persist(patch) {
    const keys = Object.entries(patch).flatMap(([group, values]) => Object.keys(values).map(id => `${group}:${id}`));
    try {
      studyStore.write(patch);
      keys.forEach(key => failedWrites.delete(key));
      $('storage-warning').hidden = failedWrites.size === 0;
      return true;
    } catch {
      keys.forEach(key => failedWrites.add(key));
      $('storage-warning').hidden = false;
      toast('浏览器未保存当前记录，请先导出备份。');
      return false;
    }
  }
  function updateCollections(latest) {
    completed = new Set(latest.completed ?? []);
    drafts = CppDrafts.migrate(latest.drafts ?? {},lessons);
    answers = latest.answers ?? {};
  }
  function draftPatch(lesson, code, stdin) {
    return {
      draftCode:{ [lesson.id]:code === lesson.code ? null : code },
      draftInput:{ [lesson.id]:stdin === (lesson.stdin ?? '') ? null : stdin },
    };
  }
  function saveEditor(field) {
    const draft = drafts[current.id] ?? { code:current.code, stdin:current.stdin ?? '' };
    const currentValue = $(field === 'code' ? 'editor' : 'stdin').value;
    const { code, stdin } = { ...draft, [field]:currentValue };
    CppDrafts.save(drafts,current,code,stdin);
    const patch = draftPatch(current,code,stdin);
    const group = field === 'code' ? 'draftCode' : 'draftInput';
    persist({ [group]:patch[group] });
  }
  function replaceDraft(code, stdin) {
    CppEditor.replaceCode(code);
    $('stdin').value = stdin;
    CppDrafts.save(drafts,current,code,stdin);
    persist(draftPatch(current,code,stdin));
    paintCode(true);
  }
  function undoReset(event) {
    if (!lastReset || lastReset.id !== current?.id) return;
    event.preventDefault(); event.stopImmediatePropagation();
    const { code, stdin } = lastReset;
    lastReset = null;
    invalidateRun('已撤销还原'); invalidateChallenge('已撤销还原，请重新验收');
    replaceDraft(code,stdin);
    syntaxChecker.cancel(); CppEditor.clearDiagnostics();
    $('run-status').textContent = '已撤销还原，等待运行';
    $('output').textContent = '已恢复还原前的代码与输入。';
  }
  function toast(text) { $('toast').textContent = text; $('toast').classList.add('visible'); clearTimeout(toastTimer); toastTimer = setTimeout(() => $('toast').classList.remove('visible'), 2800); }
  function syntaxState(state) {
    const checking = state.status === 'checking';
    $('check-syntax').disabled = checking; $('cancel-syntax').hidden = !checking;
    $('syntax-details').hidden = true; $('syntax-results').replaceChildren(); $('syntax-raw').textContent = '';
    CppEditor.setDiagnostics({ markers:[] }, 'syntax');
    if (state.status === 'idle') { $('syntax-status').textContent = state.message || '尚未检查'; return; }
    if (state.status === 'waiting') { $('syntax-status').textContent = '停止输入后自动检查…'; return; }
    if (checking) { $('syntax-status').textContent = '正在检查…'; return; }
    if (state.status === 'error') {
      $('syntax-status').textContent = '暂时无法检查'; $('syntax-summary').textContent = '检查未完成'; $('syntax-details').hidden = false; $('syntax-details').open = true; $('syntax-raw').textContent = state.message; return;
    }
    const result = state.result, errors = result.markers.filter(marker => marker.severity === 'error').length, warnings = result.markers.filter(marker => marker.severity === 'warning').length;
    $('syntax-status').textContent = result.status === 'incomplete' ? '检查未完成，请重试' : result.status === 'failed' ? errors ? `发现 ${errors} 个错误` : '编译检查未通过' : warnings ? `检查通过 · ${warnings} 个警告` : '检查通过 · 无错误';
    CppEditor.setDiagnostics(result, 'syntax');
    if (!result.diagnostics && !result.markers.length) return;
    $('syntax-details').hidden = false; $('syntax-details').open = true;
    $('syntax-summary').textContent = '语法与类型诊断'; $('syntax-raw').textContent = result.diagnostics;
    for (const marker of result.markers) {
      const button = document.createElement('button'); button.className = `syntax-diagnostic ${marker.severity}`;
      button.textContent = `${marker.line}:${marker.column} ${marker.message}`;
      button.addEventListener('click', () => {
        jumpToCodeLine(marker.line, marker.column, true);
      });
      $('syntax-results').append(button);
    }
  }
  const syntaxChecker = CppSyntax.create({
    getSnapshot: () => ({ lessonId:current.id, source:$('editor').value, compiler:$('compiler').value, flags:current.flags }),
    check: (snapshot, signal) => CppRunner.check(snapshot.source, snapshot.flags, snapshot.compiler, signal),
    onState:syntaxState,
  });
  function progress() {
    $('course-count').textContent = `${course.chapters.length} 章 · ${lessons.length} 个知识点 · 按顺序学习`;
    $('progress-label').textContent = `已学 ${completed.size} / ${lessons.length} 个知识点`;
    $('progress').max = lessons.length; $('progress').value = completed.size;
    const route = CppLearning.route(course, learningPath), routeProgress = CppLearning.progress(course, learningPath, completed);
    $('path-description').textContent = route.description;
    $('path-progress').textContent = `${route.title}：已学 ${routeProgress.completed} / ${routeProgress.total}`;
    $('learning-path').value = learningPath;
  }
  function updateCompleteButton() {
    const last = !CppLearning.next(course, learningPath, current.id), routeProgress = CppLearning.progress(course, learningPath, completed);
    $('complete').textContent = completed.size === lessons.length ? '全部知识点已学 ✓' : learningPath !== 'all' && routeProgress.completed === routeProgress.total ? '本路线已学 ✓' : last ? (completed.has(current.id) ? '本节已学 · 从目录继续学习' : '标记本节已学 ✓') : completed.has(current.id) ? '已学 · 下一知识点 →' : '标记已学，继续 →';
  }
  function outline() {
    const query = $('search').value.trim().toLowerCase();
    const previousOpen = new Set([...$('outline').querySelectorAll('details[open]')].map(x => x.dataset.chapter));
    const previousSections = new Set([...$('outline').querySelectorAll('.course-section[open]')].map(x => x.dataset.section));
    $('outline').replaceChildren();
    let count = 0;
    const sections = course.sections ?? [{ id:'basics', title:'完整 C++ 学习路线' }];
    const containers = new Map();
    const routeIds = new Set(CppLearning.route(course, learningPath).lessonIds);
    for (const section of sections) {
      const container = document.createElement('details'); container.className = 'course-section'; container.dataset.section = section.id;
      container.open = Boolean(query || previousSections.has(section.id) || (current?.chapter.section ?? 'basics') === section.id);
      const summary = document.createElement('summary'); summary.textContent = section.title; container.append(summary);
      containers.set(section.id, container);
    }
    course.chapters.forEach(chapter => {
      const entries = chapter.lessons.map(lesson => lessonsById.get(lesson.id)).filter(x => routeIds.has(x.id) && `${x.number} ${chapter.title} ${x.title} ${x.intro} ${x.trap} ${(x.pitfalls ?? []).map(p => `${p.mistake} ${p.prevention}`).join(' ')}`.toLowerCase().includes(query));
      if (!entries.length) return;
      const details = document.createElement('details'); details.className = 'chapter'; details.dataset.chapter = chapter.id;
      details.open = Boolean(query || current?.chapter.id === chapter.id || previousOpen.has(chapter.id));
      const summary = document.createElement('summary');
      summary.innerHTML = `<span>${entries[0].chapterNumber} ${escape(chapter.title)}</span><small>${entries.filter(x => completed.has(x.id)).length}/${entries.length}</small>`;
      details.append(summary);
      entries.forEach(lesson => {
        const link = document.createElement('a'); link.href = lesson.hash; link.className = `lesson-link${completed.has(lesson.id) ? ' done' : ''}`; link.textContent = `${lesson.number} ${lesson.title}`;
        if (lesson.id === current?.id) link.setAttribute('aria-current', 'page');
        link.addEventListener('click', () => toggleSidebar(false));
        details.append(link); count++;
      });
      const container = containers.get(chapter.section ?? 'basics') ?? containers.values().next().value;
      container.append(details);
    });
    for (const container of containers.values()) if (container.querySelector('.chapter')) $('outline').append(container);
    if (!count) { const p = document.createElement('p'); p.className = 'empty-search'; p.textContent = '没有找到这个知识点。试试类型名或中文关键词。'; $('outline').append(p); }
  }
  function focusLines(index = stepIndex) {
    const step = current.steps[index];
    return CppSource.focusLines($('editor').value, step.focus, { includeComments:step.focusInComments === true });
  }
  function syntax(line) {
    const tokens = /(\/\/.*$|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|^\s*#\s*\w+|\b(?:int|auto|void|const|constexpr|consteval|return|if|else|for|while|class|struct|public|private|virtual|override|template|typename|concept|requires|noexcept|try|catch|throw|new|delete|using|namespace|bool|double|char|switch|case|break|enum|co_return|co_yield|static|explicit|default|this|true|false|nullptr)\b|\b\d+(?:\.\d+)?\b)/g;
    let output = '', from = 0;
    for (const match of line.matchAll(tokens)) {
      output += escape(line.slice(from, match.index));
      const token = match[0], cls = token.startsWith('//') ? 'comment' : /^["']/.test(token) ? 'string' : /^\s*#/.test(token) ? 'preproc' : /^\d/.test(token) ? 'num' : 'keyword';
      output += `<span class="${cls}">${escape(token)}</span>`; from = match.index + token.length;
    }
    return output + escape(line.slice(from));
  }
  function externalLink() {
    const state = { sessions:[{ id:1, language:'c++', source:$('editor').value, compilers:[{ id:$('compiler').value, options:CppRunner.makeRequest('', '', current.flags).options.userArguments }], executors:[{ compiler:{ id:$('compiler').value, options:CppRunner.makeRequest('', '', current.flags).options.userArguments, libs:[] }, stdin:$('stdin').value, arguments:'' }] }] };
    const bytes = new TextEncoder().encode(JSON.stringify(state));
    let binary = ''; bytes.forEach(byte => { binary += String.fromCharCode(byte); });
    const link = $('external-run');
    const direct = `https://godbolt.org/clientstate/${encodeURIComponent(btoa(binary))}`;
    const tooLong = direct.length > 7000;
    link.href = tooLong ? 'https://godbolt.org/' : direct;
    link.textContent = tooLong ? '打开 Compiler Explorer，再粘贴已复制的代码与输入 ↗' : '带当前代码在 Compiler Explorer 中打开 ↗';
    link.title = tooLong ? '代码或标准输入太长，无法放入链接。可使用上方复制或下载。' : '';
  }
  function paintCode(scroll = false) {
    const lines = $('editor').value.split('\n');
    const experimentLines = experimentFocused && current.experimentGuide
      ? CppSource.focusLines($('editor').value, [current.experimentGuide.focus]) : null;
    const focused = new Set(diagnosticFocus ? [diagnosticFocus.line] : experimentLines ?? focusLines());
    $('highlight').innerHTML = lines.map((line, i) => `<span class="code-line${focused.has(i + 1) ? ' active' : ''}">${syntax(line) || ' '}</span>`).join('');
    $('gutter').replaceChildren();
    lines.forEach((_, i) => {
      const b = document.createElement('button'); b.textContent = i + 1; b.tabIndex = -1; b.className = focused.has(i + 1) ? 'active' : '';
      b.title = '点击行号，找到讲解这行的步骤';
      b.addEventListener('click', () => {
        const found = current.steps.findIndex((s, n) => focusLines(n).includes(i + 1));
        if (found >= 0) showStep(found, false); else toast('这一行负责补齐程序上下文，没有单独的讲解步骤。');
      }); $('gutter').append(b);
    });
    $('line-count').textContent = `${lines.length} 行`;
    $('link-status').textContent = focused.size
      ? diagnosticFocus
        ? `诊断位置：第 ${diagnosticFocus.line} 行，第 ${diagnosticFocus.column} 列`
        : `${experimentFocused ? '实验修改处' : '讲解代码'}：第 ${[...focused].join('、')} 行`
      : experimentFocused ? '实验修改处已变化，请按提示核对当前代码' : '对应代码已修改，可还原后继续联动';
    if (scroll && focused.size) $('editor').scrollTop = Math.max(0, (Math.min(...focused) - 3) * 24);
    syncScroll(); externalLink(); CppEditor.updateHighlights([...focused], scroll);
  }
  function syncScroll() { $('highlight').scrollTop = $('editor').scrollTop; $('highlight').scrollLeft = $('editor').scrollLeft; $('gutter').scrollTop = $('editor').scrollTop; }
  function jumpToCodeLine(line, column = 1, diagnostic = false) {
    if (diagnostic) { diagnosticFocus = { line, column }; paintCode(true); }
    if (CppEditor.jump(line, column)) return;
    const editor = $('editor'), lines = editor.value.split('\n');
    const start = lines.slice(0, line - 1).reduce((offset, text) => offset + text.length + 1, 0);
    editor.focus();
    const position = Math.min(start + column - 1, start + (lines[line - 1]?.length ?? 0));
    editor.setSelectionRange(position, Math.min(position + 1, start + (lines[line - 1]?.length ?? 0)));
    editor.scrollTop = Math.max(0, (line - 3) * 24);
    syncScroll();
  }
  function showStep(index, scroll = true) {
    experimentFocused = false;
    diagnosticFocus = null;
    stepIndex = index;
    $('steps').replaceChildren();
    current.steps.forEach((step, i) => {
      const card = document.createElement('section'); card.className = `step-card${i === index ? ' active' : ''}`;
      const button = document.createElement('button'); button.className = 'step-button'; button.setAttribute('aria-expanded', String(i === index)); button.setAttribute('aria-controls', `step-body-${i}`);
      button.innerHTML = `<span class="number">${i + 1}</span><span>${escape(step.title)}</span><small>${i === index ? '正在讲解' : '点击展开'}</small>`;
      button.addEventListener('click', () => { showStep(i); $('steps').querySelectorAll('.step-button')[i].focus({ preventScroll:true }); });
      const body = document.createElement('div'); body.className = 'step-body'; body.id = `step-body-${i}`; body.hidden = i !== index;
      step.body.split('\n\n').forEach(text => { const p = document.createElement('p'); p.textContent = text; body.append(p); });
      card.append(button, body); $('steps').append(card);
    });
    $('step-progress').textContent = `${index + 1} / ${current.steps.length} 步`;
    $('previous-step').disabled = index === 0; $('next-step').disabled = index === current.steps.length - 1;
    paintCode(scroll);
  }
  function quiz() {
    $('quiz-question').textContent = current.quiz.question; $('quiz-options').replaceChildren(); $('quiz-feedback').textContent = '';
    const revision = current.quizRevision ?? 1, choice = CppStudy.answerChoice(answers[current.id],current);
    const answered = Number.isInteger(choice);
    current.quiz.options.forEach((option, i) => {
      const b = document.createElement('button'); b.className = 'quiz-choice'; b.textContent = `${String.fromCharCode(65 + i)}. ${option}`;
      b.setAttribute('aria-pressed', String(choice === i));
      if (choice === i) b.classList.add(i === current.quiz.correct ? 'correct' : 'wrong');
      b.addEventListener('click', () => { answers[current.id] = { choice:i, revision }; persist({ answers:{ [current.id]:answers[current.id] } }); quiz(); $('quiz-options').children[i].focus({ preventScroll:true }); }); $('quiz-options').append(b);
    });
    $('quiz-explanation').hidden = !answered;
    $('quiz-explanation').open = false;
    $('quiz-reason').textContent = answered ? current.quiz.explanation : '';
    if (answered) $('quiz-feedback').textContent = choice === current.quiz.correct ? '答对了。' : '再试一次，或展开解析。';
  }
  function stopRun(reason = '已取消这次运行') {
    if (!controller) return;
    controller.abort(); controller = null; runNumber++;
    $('run').disabled = false; $('cancel-run').hidden = true; $('run-status').textContent = reason;
    $('output').textContent = '本次请求已取消。';
  }
  function invalidateRun(reason) {
    if (diagnosticFocus) { diagnosticFocus = null; paintCode(); }
    if (controller) { stopRun(reason); $('output').textContent = '请求已取消，请用当前代码和输入重新运行。'; }
    if (lastRunSnapshot) { $('run-status').textContent = reason+'，上一结果已过期'; $('output').textContent = '上一版本的结果（已过期）：\n'+$('output').textContent; }
    lastRunSnapshot = null; $('diagnostics').textContent = ''; $('diagnostics-details').open = false; $('error-lines').replaceChildren();
  }
  function stopChallenge(reason = '已取消验收') {
    if (!challengeController) return;
    challengeController.abort(); challengeController = null; challengeNumber++;
    $('check-challenge').disabled = false; $('cancel-challenge').hidden = true;
    $('challenge-status').textContent = reason;
  }
  function invalidateChallenge(reason) {
    stopChallenge(reason);
    $('challenge-results').replaceChildren();
    if (current?.challenge) $('challenge-status').textContent = reason;
  }
  async function checkChallenge() {
    if (!current.challenge) return;
    stopRun(); stopChallenge();
    const local = new AbortController(); challengeController = local;
    const number = ++challengeNumber, id = current.id, code = $('editor').value, compiler = $('compiler').value, flags = current.flags;
    const snapshot = {cases:current.challenge.cases};
    $('check-challenge').disabled = true; $('cancel-challenge').hidden = false;
    $('challenge-results').replaceChildren(); $('challenge-status').textContent = '正在编译当前代码并逐个运行验收输入…';
    let timeout = false;
    const timer = setTimeout(() => { timeout = true; local.abort(); }, 120000);
    try {
      const result = await CppChallenges.verify(snapshot, test => CppRunner.run(code, test.stdin, flags, compiler, local.signal), {
        signal:local.signal,
        onResult(item,index) {
          if (number !== challengeNumber || current.id !== id || $('editor').value !== code || $('compiler').value !== compiler) return;
          const block = document.createElement('details'); block.className = 'challenge-result'; block.open = !item.passed;
          const title = document.createElement('summary'); title.textContent = `${item.passed ? '通过' : '未通过'}：${item.label}`;
          const body = document.createElement('pre'); body.textContent = `输入：\n${snapshot.cases[index - 1].stdin}\n期望：\n${item.expected}\n实际：\n${item.output}${item.diagnostics ? '\n诊断：\n'+item.diagnostics : ''}`;
          block.append(title,body); $('challenge-results').append(block);
          $('challenge-status').textContent = `已核对 ${index} / ${snapshot.cases.length} 个用例`;
        }
      });
      if (number === challengeNumber && current.id === id) $('challenge-status').textContent = `通过 ${result.passed} / ${result.total} 个验收用例。请继续按要求检查边界和资源行为。`;
    } catch (error) {
      if (number === challengeNumber) $('challenge-status').textContent = timeout ? '验收请求超时，请重试' : error.name === 'AbortError' ? '已取消验收' : error.message;
    } finally {
      clearTimeout(timer);
      if (number === challengeNumber) { challengeController = null; $('check-challenge').disabled = false; $('cancel-challenge').hidden = true; }
    }
  }
  function loadLesson(id) {
    experimentFocused = false;
    diagnosticFocus = null;
    const lesson = lessonsById.get(id) ?? lessons[0];
    stopRun(); stopChallenge(); lastRunSnapshot = null; lastReset = null; current = lesson;
    const section = course.sections.find(section => section.id === current.chapter.section);
    $('breadcrumb').textContent = `${section?.title ?? '课程'} / ${current.chapterNumber} ${current.chapter.title}`;
    $('lesson-number').textContent = current.number;
    $('standard').textContent = `最低 C++${current.standard} · 运行 C++26`;
    $('lesson-title').textContent = current.title; $('intro').textContent = current.intro;
    const levels = {core:'主线知识',reference:'补充查阅',advanced:'进阶知识',frontier:'C++26 前沿'};
    $('lesson-level').textContent = levels[current.level] ?? '专题知识';
    const route = CppLearning.route(course, learningPath);
    $('lesson-route').textContent = route.lessonIds.includes(current.id) ? `当前路线：${route.title}` : `当前知识点不在“${route.title}”中，书签仍可直接访问`;
    $('prerequisites').replaceChildren();
    if (current.prerequisites?.length) {
      const label = document.createElement('span'); label.textContent = '建议先学：'; $('prerequisites').append(label);
      let count = 0;
      for (const prerequisite of current.prerequisites) {
        const item = lessonsById.get(prerequisite);
        if (item) {
          if (count++) $('prerequisites').append(document.createTextNode(' · '));
          const link = document.createElement('a'); link.href = item.hash; link.textContent = item.title;
          $('prerequisites').append(link);
        }
      }
    }
    $('challenge').hidden = !current.challenge;
    if (current.challenge) {
      $('challenge-objective').textContent = current.challenge.objective;
      for (const [element,values] of [['challenge-requirements',current.challenge.requirements],['challenge-hints',current.challenge.hints]]) {
        $(element).replaceChildren(); for (const value of values) { const li = document.createElement('li'); li.textContent = value; $(element).append(li); }
      }
      $('challenge-status').textContent = `共有 ${current.challenge.cases.length} 个验收用例。可以先开始挑战，再按需查看参考实现。`;
      $('challenge-results').replaceChildren();
    }
    $('trap').textContent = current.trap; $('experiment').textContent = current.experiment;
    const guide = current.experimentGuide;
    $('experiment-prediction').hidden = !guide;
    $('experiment-prediction').textContent = guide ? `先预测 · ${guide.prediction}` : '';
    $('edit-focus').textContent = guide ? '定位修改处' : '去编辑代码';
    $('experiment-observation').hidden = !guide;
    $('experiment-observation').open = false;
    $('experiment-result').textContent = guide?.observation ?? '';
    $('rule-table-section').hidden = !current.ruleTable;
    $('rule-table').replaceChildren();
    if (current.ruleTable) {
      const table = $('rule-table'), caption = document.createElement('caption');
      caption.textContent = current.ruleTable.caption; table.append(caption);
      const head = document.createElement('thead'), headRow = document.createElement('tr');
      for (const label of current.ruleTable.headers) { const cell = document.createElement('th'); cell.scope = 'col'; cell.textContent = label; headRow.append(cell); }
      head.append(headRow); table.append(head);
      const body = document.createElement('tbody');
      for (const values of current.ruleTable.rows) {
        const row = document.createElement('tr');
        values.forEach((value, index) => { const cell = document.createElement(index === 0 ? 'th' : 'td'); if (index === 0) cell.scope = 'row'; cell.textContent = value; row.append(cell); });
        body.append(row);
      }
      table.append(body);
    }
    $('pitfalls').replaceChildren();
    for (const item of current.pitfalls ?? []) {
      const block = document.createElement('div'); block.className = 'pitfall';
      const title = document.createElement('strong'); title.textContent = item.mistake;
      const reason = document.createElement('p'); reason.textContent = item.reason;
      const prevention = document.createElement('p'); prevention.textContent = `避免方式：${item.prevention}`;
      block.append(title, reason, prevention); $('pitfalls').append(block);
    }
    $('followup').hidden = !current.followup;
    $('followup-question').textContent = current.followup?.question ?? '';
    $('followup-answer').textContent = current.followup?.answer ?? '';
    for (const details of $('followup').querySelectorAll('details')) details.open = false;
    $('editor').value = typeof drafts[current.id]?.code === 'string' ? drafts[current.id].code : current.code;
    CppEditor.selectLesson(current.id);
    $('stdin').value = typeof drafts[current.id]?.stdin === 'string' ? drafts[current.id].stdin : current.stdin ?? '';
    const compiler = $('compiler');
    const compilerId = current.compiler || 'g162';
    compiler.querySelector('[data-lesson-compiler]')?.remove();
    if (![...compiler.options].some(option => option.value === compilerId)) {
      const option = new Option(compilerId,compilerId);
      option.dataset.lessonCompiler = '';
      compiler.add(option);
    }
    compiler.value = compilerId;
    $('flags').textContent = `-std=c++26${current.flags ? ` ${current.flags}` : ''}`;
    $('expected').textContent = current.expected; $('output-note').textContent = current.outputNote || '此处是原始示例的参考输出；修改代码后，实际结果可能不同。';
    $('run-status').textContent = '还没有运行'; $('output').textContent = '运行代码，看看实际发生了什么。'; $('diagnostics').textContent = ''; $('diagnostics-details').open = false; $('error-lines').replaceChildren();
    $('references').replaceChildren();
    current.refs.forEach(ref => { const li = document.createElement('li'), a = document.createElement('a'); a.href = ref.url; a.target = '_blank'; a.rel = 'noopener noreferrer'; a.textContent = ref.label; li.append(a); $('references').append(li); });
    if (current.relatedExample) {
      const li = document.createElement('li'), a = document.createElement('a'); a.href = current.relatedExample; a.target = '_blank'; a.rel = 'noopener noreferrer'; a.textContent = '配套多文件源码与实际构建方式'; li.append(a); $('references').append(li);
    }
    $('previous-lesson').disabled = !CppLearning.previous(course, learningPath, current.id);
    updateCompleteButton();
    showStep(0); quiz(); progress(); outline(); persist({ settings:{ last:current.id } });
    syntaxChecker.cancel();
    document.title = `${current.title} · ${course.title}`;
  }
  async function run() {
    stopRun(); stopChallenge(); lastRunSnapshot = null;
    const localController = new AbortController(); controller = localController;
    const number = ++runNumber, id = current.id, code = $('editor').value, input = $('stdin').value, compiler = $('compiler').value, flags = current.flags;
    $('run').disabled = true; $('cancel-run').hidden = false; $('run-status').textContent = '正在编译并执行…'; $('output').textContent = '等待编译服务返回实际结果…'; $('diagnostics').textContent = ''; $('error-lines').replaceChildren();
    let timeout = false; const timer = setTimeout(() => { timeout = true; localController.abort(); }, 60000);
    try {
      const result = await CppRunner.run(code, input, flags, compiler, localController.signal);
      if (number !== runNumber || current.id !== id || $('compiler').value !== compiler || current.flags !== flags) return;
      const statuses = { success:`已运行 · 退出码 ${result.exitCode}`, 'compile-error':'编译失败', 'runtime-error':`已运行 · 退出码 ${result.exitCode}（非零）`, 'not-executed':'编译服务未执行程序', incomplete:'运行结果未完成，请重试' };
      $('run-status').textContent = statuses[result.status] + (result.timedOut ? ' · 超时' : '') + (result.truncated ? ' · 输出已截断' : '');
      $('output').textContent = result.output || (result.status === 'success' || result.status === 'runtime-error' ? '程序已结束，没有标准输出。' : '没有程序标准输出，请查看诊断。');
      $('diagnostics').textContent = result.diagnostics || '没有诊断信息。'; $('diagnostics-details').open = result.status !== 'success' || Boolean(result.diagnostics);
      if (code === $('editor').value) CppEditor.setDiagnostics(result);
      result.lines.forEach(line => { const b = document.createElement('button'); b.textContent = `定位第 ${line} 行`; b.addEventListener('click', () => jumpToCodeLine(line, 1, true)); $('error-lines').append(b); });
      if (result.status === 'success' && result.output.endsWith('unavailable: standard branch not executed')) $('run-status').textContent = '已运行检测分支 · 标准特性未执行';
      if (code === $('editor').value && input === $('stdin').value) lastRunSnapshot = {id,code,input,compiler,flags};
      if (code !== $('editor').value || input !== $('stdin').value) { $('run-status').textContent += ' · 运行时的代码或输入已修改'; $('error-lines').replaceChildren(); }
    } catch (error) {
      if (number !== runNumber || current.id !== id || $('compiler').value !== compiler || current.flags !== flags) return;
      $('run-status').textContent = timeout ? '请求超过 60 秒，已停止等待' : error.name === 'AbortError' ? '已取消' : '暂时无法连接编译服务';
      $('output').textContent = timeout ? '稍后重试，或带当前代码到 Compiler Explorer 中运行。' : error.name === 'AbortError' ? '本次请求已取消。' : `${error.message}\n可以保留代码并重试，也可使用下方的外部运行入口。`;
    } finally {
      clearTimeout(timer);
      if (number === runNumber) { controller = null; $('run').disabled = false; $('cancel-run').hidden = true; }
    }
  }
  function toggleSidebar(open) { $('sidebar').classList.toggle('visible', open); $('outline-button').setAttribute('aria-expanded', String(open)); syncSidebarAccessibility(); }
  function syncSidebarAccessibility() {
    const hidden = window.matchMedia('(max-width: 920px)').matches && !$('sidebar').classList.contains('visible');
    $('sidebar').inert = hidden; $('sidebar').setAttribute('aria-hidden',String(hidden));
    if (hidden && $('sidebar').contains(document.activeElement)) $('outline-button').focus();
  }
  window.addEventListener('resize',syncSidebarAccessibility); syncSidebarAccessibility();
  if (saved.dark) document.body.classList.add('dark');
  $('search').addEventListener('input', outline);
  $('previous-step').addEventListener('click', () => showStep(stepIndex - 1)); $('next-step').addEventListener('click', () => showStep(stepIndex + 1));
  $('previous-lesson').addEventListener('click', () => goToLesson(CppLearning.previous(course, learningPath, current.id)));
  $('complete').addEventListener('click', () => { completed.add(current.id); persist({ completed:{ [current.id]:true } }); const next = CppLearning.next(course, learningPath, current.id); if (next) goToLesson(next); else { progress(); outline(); updateCompleteButton(); toast('已到路线末节。已学数量仍按你的实际标记统计。'); } });
  $('editor').addEventListener('input', () => { lastReset = null; invalidateRun('代码已修改'); invalidateChallenge('代码已修改，请重新验收'); saveEditor('code'); paintCode(); CppEditor.clearDiagnostics(); syntaxChecker.changed(); });
  document.addEventListener('cpp-editor-ready', () => paintCode(true));
  $('editor').addEventListener('scroll', syncScroll);
  $('editor').addEventListener('keydown', event => { if (event.key === 'Tab' && !event.shiftKey) { event.preventDefault(); const e = $('editor'), start = e.selectionStart, end = e.selectionEnd; e.setRangeText('    ', start, end, 'end'); e.dispatchEvent(new Event('input')); } });
  $('stdin').addEventListener('input', () => { lastReset = null; invalidateRun('标准输入已修改'); saveEditor('stdin'); externalLink(); });
  $('compiler').addEventListener('change', () => {
    diagnosticFocus = null; paintCode();
    stopRun(); lastRunSnapshot = null; invalidateChallenge('编译器已修改，请重新验收'); externalLink(); CppEditor.clearDiagnostics(); syntaxChecker.cancel();
    $('run-status').textContent = '编译器已切换，等待运行'; $('output').textContent = '请使用当前编译器重新运行代码。';
    $('diagnostics').textContent = ''; $('diagnostics-details').open = false; $('error-lines').replaceChildren();
  });
  $('reset-code').addEventListener('click', () => {
    const code = $('editor').value, stdin = $('stdin').value;
    const presetInput = current.stdin ?? '';
    if (code !== current.code || stdin !== presetInput) lastReset = { id:current.id, code, stdin };
    invalidateRun('已还原参考代码'); invalidateChallenge('已还原参考代码，请重新验收');
    replaceDraft(current.code,presetInput);
    $('run-status').textContent = '已还原，等待运行'; $('output').textContent = '运行原始代码，核对参考输出。';
    CppEditor.clearDiagnostics(); syntaxChecker.cancel();
    toast(lastReset ? '已还原。可用「撤销」恢复原来的代码与输入。' : '当前已是参考代码与输入。');
  });
  $('undo-code').addEventListener('click',undoReset,true);
  document.addEventListener('keydown', event => {
    if ((event.ctrlKey || event.metaKey) && !event.shiftKey && !event.altKey && event.key.toLowerCase() === 'z' && event.target.closest?.('.code-panel')) undoReset(event);
  },true);
  $('copy-code').addEventListener('click', async () => { try { await navigator.clipboard.writeText($('editor').value); toast('代码已复制。'); } catch { CppEditor.selectAll(); toast('代码已选中，请按 ⌘C 或 Ctrl+C 复制。'); } });
  $('download-code').addEventListener('click', () => { const a = document.createElement('a'), url = URL.createObjectURL(new Blob([$('editor').value], { type:'text/plain;charset=utf-8' })); a.href = url; a.download = `${current.number}.cpp`; a.click(); setTimeout(() => URL.revokeObjectURL(url), 1000); });
  for (const [button, target] of [['jump-to-run','run'], ['back-to-lesson','lesson-title']]) {
    $(button).addEventListener('click', () => {
      if (button === 'back-to-lesson') {
        showStep(stepIndex, false);
        const [line] = focusLines();
        if (line) jumpToCodeLine(line);
      }
      $(target).scrollIntoView({ block:'center' });
      $(target).focus({ preventScroll:true });
    });
  }
  $('edit-focus').addEventListener('click', () => {
    const editorView = $('monaco-editor').hidden ? document.querySelector('.editor-wrap') : $('monaco-editor');
    editorView.scrollIntoView({ block:'center' });
    const guide = current.experimentGuide;
    if (guide) {
      const lines = CppSource.focusLines($('editor').value, [guide.focus]);
      if (lines.length === 1) {
        diagnosticFocus = null;
        experimentFocused = true;
        paintCode(true);
        jumpToCodeLine(lines[0]);
        return;
      }
      toast('当前草稿找不到唯一的修改处。可按实验提示核对代码。');
    }
    CppEditor.focus();
  });
  document.addEventListener('cpp-code-line', event => { const found = current.steps.findIndex((step, index) => focusLines(index).includes(event.detail)); if (found >= 0) showStep(found, false); });
  $('run').addEventListener('click', run); $('cancel-run').addEventListener('click', () => stopRun());
  $('check-syntax').addEventListener('click', () => syntaxChecker.checkNow());
  $('cancel-syntax').addEventListener('click', () => syntaxChecker.cancel('本次检查已取消'));
  $('auto-syntax').checked = CppSyntax.initialAutomatic(saved);
  syntaxChecker.setAutomatic($('auto-syntax').checked);
  $('auto-syntax').addEventListener('change', () => { syntaxChecker.setAutomatic($('auto-syntax').checked); persist({ settings:{ autoSyntax:$('auto-syntax').checked, autoSyntaxPreferenceVersion:1 } }); });
  $('outline-button').addEventListener('click', () => toggleSidebar(!$('sidebar').classList.contains('visible')));
  $('theme-button').addEventListener('click', () => persist({ settings:{ dark:document.body.classList.toggle('dark') } }));
  $('clear-progress').addEventListener('click', () => {
    if (!confirm('清除本机的已学标记和测验记录？代码草稿将保留。')) return;
    const latest = readStudy() ?? state();
    persist({
      completed:Object.fromEntries([...new Set([...latest.completed,...completed])].map(id => [id,null])),
      answers:Object.fromEntries([...new Set([...Object.keys(latest.answers),...Object.keys(answers)])].map(id => [id,null])),
    });
    completed.clear(); answers = {}; progress(); outline(); quiz(); updateCompleteButton();
  });
  $('course-title').textContent = course.title;
  for (const route of CppLearning.routes(course)) { const option = document.createElement('option'); option.value = route.id; option.textContent = `${route.title}（${route.lessonIds.length}）`; $('learning-path').append(option); }
  $('learning-path').addEventListener('change', () => {
    learningPath = $('learning-path').value; $('search').value = '';
    const route = CppLearning.route(course, learningPath);
    if (!route.lessonIds.includes(current.id)) goToLesson(CppLearning.firstPending(course, learningPath, completed));
    else loadLesson(current.id);
    progress(); outline(); persist({ settings:{ learningPath } });
  });
  $('resume-path').addEventListener('click', () => goToLesson(CppLearning.firstPending(course, learningPath, completed)));
  $('start-challenge').addEventListener('click', () => {
    if (!current.challenge) return;
    if ($('editor').value !== current.code && $('editor').value !== current.challenge.starterCode && !confirm('当前有个人代码。开始挑战会替换为起始程序，建议先导出学习记录。继续？')) return;
    stopRun(); lastRunSnapshot = null; lastReset = null; invalidateChallenge('已加载起始程序，请重新验收');
    replaceDraft(current.challenge.starterCode,current.stdin ?? ''); syntaxChecker.cancel();
    $('run-status').textContent = '起始代码已加载，等待运行'; $('output').textContent = '按任务要求补齐程序后运行，或执行验收用例。'; $('diagnostics').textContent = ''; $('diagnostics-details').open = false; $('error-lines').replaceChildren(); CppEditor.clearDiagnostics();
    $('challenge-status').textContent = '已加载起始程序。按任务要求补齐 TODO 后运行验收用例。'; CppEditor.focus();
  });
  $('show-reference').addEventListener('click', () => { $('reference-code').textContent = current.code; $('reference-dialog').showModal(); });
  $('close-reference').addEventListener('click', () => $('reference-dialog').close());
  $('check-challenge').addEventListener('click', checkChallenge); $('cancel-challenge').addEventListener('click', () => stopChallenge());
  $('export-study').addEventListener('click', () => {
    const latest = failedWrites.size ? null : readStudy();
    const backup = latest ? { ...state(), completed:latest.completed, answers:latest.answers, drafts:CppDrafts.migrate(latest.drafts,lessons) } : state();
    const link = document.createElement('a'), url = URL.createObjectURL(new Blob([JSON.stringify(CppStudy.encode(backup),null,2)],{type:'application/json;charset=utf-8'}));
    link.href = url; link.download = 'cpp26-learning-records.json'; link.click(); setTimeout(() => URL.revokeObjectURL(url),1000);
    toast('学习记录已导出，包含个人代码和标准输入。');
  });
  $('import-study').addEventListener('click', () => { $('study-file').value = ''; $('study-file').click(); });
  $('study-file').addEventListener('change', async () => {
    const file = $('study-file').files[0]; if (!file) return;
    try {
      if (file.size > 8*1024*1024) throw new Error('学习记录超过 8 MiB，请检查所选文件');
      const imported = CppStudy.decode(JSON.parse(await file.text()),lessons);
      if (!confirm(`将合并 ${imported.state.completed.length} 个已学标记、${Object.keys(imported.state.drafts).length} 个草稿。已有个人草稿保留，未知ID和过期答案跳过。导入？`)) return;
      let archiveMissing = false;
      if (Object.keys(imported.state.drafts).length) {
        try { await CppDrafts.ensureBaselines(); } catch { archiveMissing = true; }
      }
      const latest = (failedWrites.size ? null : readStudy()) ?? state();
      const existing = { ...state(), completed:latest.completed, answers:latest.answers, drafts:latest.drafts };
      const merged = CppStudy.merge(existing,imported.state,lessons);
      const patch = {
        completed:Object.fromEntries(imported.state.completed.map(id => [id,true])),
        answers:Object.fromEntries(Object.keys(imported.state.answers).map(id => [id,merged.answers[id]])),
        draftCode:{}, draftInput:{}, settings:{},
      };
      for (const name of ['learningPath','dark','autoSyntax','autoSyntaxPreferenceVersion']) {
        if (Object.hasOwn(imported.state,name)) patch.settings[name] = merged[name];
      }
      for (const id of Object.keys(imported.state.drafts)) {
        if (Object.hasOwn(existing.drafts,id)) continue;
        const lesson = lessonsById.get(id);
        const draft = CppDrafts.migrate({ [id]:merged.drafts[id] },[lesson])[id];
        const change = draftPatch(lesson,draft?.code ?? lesson.code,draft?.stdin ?? lesson.stdin ?? '');
        patch.draftCode[id] = change.draftCode[id];
        patch.draftInput[id] = change.draftInput[id];
      }
      stopRun(); stopChallenge(); completed = new Set(merged.completed); drafts = CppDrafts.migrate(merged.drafts,lessons); answers = merged.answers;
      if (CppLearning.routes(course).some(route => route.id === merged.learningPath)) learningPath = merged.learningPath;
      document.body.classList.toggle('dark',Boolean(merged.dark)); $('auto-syntax').checked = CppSyntax.initialAutomatic(merged); syntaxChecker.setAutomatic($('auto-syntax').checked);
      const target = lessonsById.get(imported.state.last) ?? current;
      if (imported.state.last) patch.settings.last = target.id;
      const stored = persist(patch);
      if (location.hash === target.hash) loadLesson(target.id); else goToLesson(target.id);
      progress(); outline();
      toast(stored ? `记录已合并${imported.ignored.length ? `，跳过 ${imported.ignored.length} 个未知或过期项` : ''}。${archiveMissing ? '旧原例档案暂不可用，草稿已原样恢复。' : ''}` : '记录已合并到当前页面，但浏览器保存失败。请先导出备份。');
    } catch (error) { toast('导入失败：'+error.message); }
  });
  $('sources-content').innerHTML = `<p>课程以 C++26 为学习目标。核验日期与所用工具链见<a href="VERIFICATION.md" target="_blank" rel="noopener noreferrer">课程验收记录</a>。</p><h3>知识依据</h3><ul><li><a href="https://en.cppreference.com/w/cpp.html" target="_blank" rel="noopener noreferrer">cppreference</a>：语言与标准库参考。每个知识点链接到对应条目。</li><li><a href="https://eel.is/c++draft/" target="_blank" rel="noopener noreferrer">公开工作草案</a>：核对规范规则，内容可能随工作草案更新。</li><li><a href="https://www.open-std.org/jtc1/sc22/wg21/docs/papers/" target="_blank" rel="noopener noreferrer">WG21 提案</a>：C++26 新特性的动机与具体设计，查看课程标出的提案版本。</li><li><a href="https://gcc.gnu.org/projects/cxx-status.html" target="_blank" rel="noopener noreferrer">GCC 官方实现状态</a>与 <a href="https://clang.llvm.org/cxx_status.html" target="_blank" rel="noopener noreferrer">Clang 官方实现状态</a>：语言支持与额外编译选项。</li></ul><h3>真实编译运行</h3><p>使用 <a href="https://github.com/compiler-explorer/compiler-explorer/blob/main/docs/API.md" target="_blank" rel="noopener noreferrer">Compiler Explorer 官方 API</a>。浏览器把当前代码与标准输入交给远端编译器，返回真实输出。点击运行或检查语法时提交代码；开启自动检查后会在停止输入时提交。草稿与学习记录保存在本机。</p><p>默认 GCC 16.2，使用 -std=c++26、-Wall、-Wextra、-pedantic、-pthread。反射与契约的额外选项显示在编译器旁边。选择 Clang 时须确认相应特性支持。未实现的新库会通过特性检测提示，标准分支保留在代码里；提示不代表该分支已经运行。</p><p>需要网络。服务排队、超时或限流时可以稍后重试；下方外部链接会带上当前代码和输入。取消会停止浏览器等待，远端已启动的编译可能继续执行。不能使用本地文件或本机命令。</p><h3>怎么学</h3><p>按目录顺序阅读。点击每个步骤，右侧对应代码行会高亮；点击对应行号也能返回步骤。先运行原例，再按动手建议改代码，最后回答理解题。已学标记由你手动确认。</p><h3>教学形式参考</h3><p><a href="https://www.learncpp.com/" target="_blank" rel="noopener noreferrer">LearnCpp</a> 的先后依赖和细分知识点，以及 <a href="https://www.learn-cpp.org/" target="_blank" rel="noopener noreferrer">learn-cpp.org</a> 的短练习形式。课程讲解与示例独立编写。</p>`;
  $('sources-button').addEventListener('click', () => $('sources-dialog').showModal()); $('close-dialog').addEventListener('click', () => $('sources-dialog').close());
  document.addEventListener('keydown', event => { if ((event.ctrlKey || event.metaKey) && event.key === 'Enter') { event.preventDefault(); if (!controller) run(); } if (event.key === 'Escape') toggleSidebar(false); });
  function missingLesson() {
    history.replaceState(null,'',current.hash);
    toast('这个课节号不存在，已定位到当前课节。');
  }
  window.addEventListener('storage', event => {
    if (!event.key?.startsWith(studyStore.prefix) || event.key.startsWith(`${studyStore.prefix}settings:`) || failedWrites.size) return;
    const latest = readStudy();
    if (!latest) return;
    updateCollections(latest);
    if (event.key.startsWith(`${studyStore.prefix}completed:`)) { progress(); outline(); updateCompleteButton(); }
    if (event.key === `${studyStore.prefix}answers:${current.id}`) quiz();
  });
  window.addEventListener('hashchange', () => {
    if (location.hash === '#lesson') { $('lesson').focus(); return; }
    const lesson = lessonsByHash.get(location.hash);
    if (!lesson) { if (location.hash) missingLesson(); return; }
    loadLesson(lesson.id);
    $('lesson').scrollIntoView({ block:'start' });
    $('lesson').focus({ preventScroll:true });
  });
  const initial = lessonsByHash.get(location.hash);
  loadLesson(initial?.id ?? saved.last);
  if (!initial && location.hash && location.hash !== '#lesson') missingLesson();
  if (Object.keys(drafts).length) CppDrafts.ensureBaselines().then(() => {
    const shown = $('editor').value, before = drafts[current.id]?.code;
    drafts = CppDrafts.migrate(drafts,lessons);
    const upgraded = drafts[current.id]?.code ?? current.code;
    if (shown === before && upgraded !== shown) { invalidateRun('原例已更新'); invalidateChallenge('原例已更新，请重新验收'); $('editor').value = upgraded; paintCode(false); CppEditor.clearDiagnostics(); syntaxChecker.cancel(); }
  }).catch(error => toast(error.message));
})();
