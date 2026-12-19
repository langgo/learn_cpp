import {LessonEditor} from './editor.js';

const $ = id => document.getElementById(id);
const text = (id, value) => { $(id).textContent = value ?? ''; };
const node = (tag, value, className) => { const item = document.createElement(tag); if (value !== undefined) item.textContent = value; if (className) item.className = className; return item; };
const progressKey = 'rust-interactive.progress.v1';
const draftPrefix = 'rust-interactive.draft.v1:';
const quizPrefix = 'rust-interactive.quiz.v1:';
const settingsKey = 'rust-interactive.settings.v1';
const storedRecords = new Map();
let storageWarning = false;
const compactNavigation = matchMedia('(max-width: 950px)');
let completed = new Set();
try { completed = new Set(JSON.parse(localStorage.getItem(progressKey) || '[]')); } catch { /* Storage can be unavailable in a private browser. */ }
let course, ordered = [], lesson, files = {}, currentFile = '', currentCommands = [], focusedLine = 0, diagnostics = [], revision = 0, active = null, checkTimer, toastTimer;
let draftSignature = '', loadingLesson = false, experimentApplied = false;
let workspaceMode = 'example', workspaceChallengeSignature = '', readonlySources = {};
let lessonLoad = 0;

function toast(message) {
  text('toast', message); $('toast').hidden = false;
  clearTimeout(toastTimer); toastTimer = setTimeout(() => { $('toast').hidden = true; }, 3500);
}
function readStored(key, fallback) {
  if (storedRecords.has(key)) return storedRecords.get(key) ?? fallback;
  try { const value = JSON.parse(localStorage.getItem(key) || 'null'); storedRecords.set(key, value); return value ?? fallback; }
  catch { return fallback; }
}
function writeStored(key, value) {
  // Keep the same-page copy even if the browser has no storage or is full.
  storedRecords.set(key, value);
  try { if (value === null) localStorage.removeItem(key); else localStorage.setItem(key, JSON.stringify(value)); }
  catch { if (!storageWarning) { storageWarning = true; toast('浏览器未能保存草稿；本页切课会保留，刷新后可能无法恢复。'); } }
}
function sourceSignature(sourceFiles) {
  // Canonical source JSON is an exact, collision-free content signature.
  return JSON.stringify(Object.fromEntries(Object.entries(sourceFiles).sort(([a], [b]) => a.localeCompare(b))));
}
function quizSignature() { return JSON.stringify(lesson.quiz || null); }
function commandSignature() { return JSON.stringify([lesson.commands || [], lesson.experiment?.commands || []]); }
function challengeSignature() { return lesson.challenge ? JSON.stringify([sourceSignature(lesson.challenge.source_files || {}), lesson.challenge.entry, lesson.challenge.test_action, lesson.challenge.readonly_files || []]) : ''; }
function currentDraft(record) { return record.source_signature === sourceSignature(lesson.source_files) && (record.workspace_mode !== 'challenge' || record.challenge_signature === challengeSignature()); }
function workspaceFromDraft(record) {
  workspaceMode = record?.workspace_mode === 'challenge' ? 'challenge' : 'example';
  workspaceChallengeSignature = workspaceMode === 'challenge' ? record.challenge_signature : '';
  readonlySources = {};
  if (workspaceMode === 'challenge') {
    const latest = workspaceChallengeSignature === challengeSignature();
    const paths = latest ? lesson.challenge?.readonly_files || [] : record.readonly_files || [];
    for (const path of paths) {
      const value = latest ? lesson.challenge?.source_files?.[path] : files[path];
      if (typeof value === 'string') readonlySources[path] = value;
    }
  }
  restoreReadonlyFiles();
}
function restoreReadonlyFiles() { for (const [path, source] of Object.entries(readonlySources)) files[path] = source; }
function readonlyFile(path) { return Object.hasOwn(readonlySources, path); }
function draftState() {
  const value = readStored(draftPrefix + lesson.id, {drafts: []});
  return {drafts: Array.isArray(value.drafts) ? value.drafts.filter(draft => typeof draft.source_signature === 'string' && draft.files && Object.values(draft.files).every(source => typeof source === 'string')) : []};
}
function saveDraft() {
  if (!lesson || !currentFile || loadingLesson) return;
  files[currentFile] = editor.value;
  restoreReadonlyFiles();
  const state = draftState();
  const record = {source_signature: draftSignature, files: {...files}, input: $('input').value, args: $('args').value, active_file: currentFile,
    prediction: $('prediction').value, experiment_applied: experimentApplied, command_signature: commandSignature(), saved_at: Date.now(), workspace_mode: workspaceMode, challenge_signature: workspaceChallengeSignature, readonly_files: Object.keys(readonlySources)};
  const meaningful = workspaceMode === 'challenge' || sourceSignature(files) !== draftSignature || record.input !== (lesson.input || '') || record.args !== JSON.stringify(lesson.args || []) || record.prediction || experimentApplied || currentFile !== lesson.entry;
  state.drafts = state.drafts.filter(draft => draft.source_signature !== draftSignature || (draft.workspace_mode || 'example') !== workspaceMode || (workspaceMode === 'challenge' && draft.challenge_signature !== workspaceChallengeSignature));
  if (meaningful) state.drafts.push(record);
  writeStored(draftPrefix + lesson.id, state.drafts.length ? state : null);
}
function chooseQuiz(index, persist = true) {
  if ((loadingLesson && persist) || !lesson.quiz || !Number.isInteger(index) || index < 0 || index >= lesson.quiz.options.length) return;
  for (const [position, button] of [...$('quiz-options').children].entries()) {
    button.classList.toggle('chosen', position === index); button.setAttribute('aria-pressed', String(position === index));
  }
  const right = index === lesson.quiz.answer;
  text('quiz-feedback', (right ? '正确。' : '再想一想。') + lesson.quiz.explanation);
  $('quiz-feedback').className = right ? 'success' : 'failure';
  if (persist) {
    const previous = readStored(quizPrefix + lesson.id, {answers: {}});
    const answers = previous.answers && typeof previous.answers === 'object' ? {...previous.answers} : {};
    answers[quizSignature()] = index; writeStored(quizPrefix + lesson.id, {answers}); saveDraft();
  }
}
function restoreQuiz() {
  let note = $('quiz-version-note');
  if (!note) { note = node('p', '', 'muted'); note.id = 'quiz-version-note'; $('quiz').insertBefore(note, $('quiz-options')); }
  const {answers = {}} = readStored(quizPrefix + lesson.id, {answers: {}});
  const selection = answers[quizSignature()];
  note.hidden = Number.isInteger(selection) || !Object.keys(answers).length;
  note.textContent = note.hidden ? '' : '题目已更新，旧题的选择已保留，不会自动用于本题。';
  if (Number.isInteger(selection)) chooseQuiz(selection, false);
}
function draftCommands(record) {
  experimentApplied = !!record?.experiment_applied && record.command_signature === commandSignature();
  resetCommands();
  if (workspaceMode === 'challenge') { currentCommands = structuredClone(lesson.challenge?.commands ?? lesson.commands ?? []); renderCommands(); }
  if (experimentApplied) { currentCommands = structuredClone(lesson.experiment?.commands ?? lesson.commands ?? []); renderCommands(); }
}
function renderDraftNotice() {
  let notice = $('draft-notice');
  if (!notice) { notice = node('section', undefined, 'input-detail'); notice.id = 'draft-notice'; notice.setAttribute('aria-label', '草稿版本'); $('workbench').insertBefore(notice, $('file-tabs')); }
  const originalSignature = sourceSignature(lesson.source_files);
  const older = draftState().drafts.filter(draft => !currentDraft(draft)).sort((a, b) => b.saved_at - a.saved_at);
  notice.hidden = !older.length; notice.replaceChildren(); if (!older.length) return;
  notice.append(node('p', draftSignature !== originalSignature || (workspaceMode === 'challenge' && workspaceChallengeSignature !== challengeSignature()) ? '当前显示旧版草稿。课件源码或起始工程已更新；还原可查看新版原例。' : '课件源码或起始工程已更新。旧版草稿已保留，可手动恢复查看。'));
  const versions = node('select'); versions.id = 'draft-version'; versions.setAttribute('aria-label', '选择旧版草稿'); versions.style.maxWidth = '100%';
  older.forEach((draft, index) => { const option = node('option', `旧版草稿 ${index + 1} · ${new Date(draft.saved_at).toLocaleString()}`); option.value = index; versions.append(option); });
  const button = node('button', '恢复旧草稿'); button.id = 'restore-previous-draft'; button.type = 'button';
  button.addEventListener('click', () => restorePreviousDraft(older[Number(versions.value)]));
  notice.append(versions, button);
}
function restorePreviousDraft(record) {
  saveDraft(); loadingLesson = true; changed();
  files = {...record.files}; currentFile = ''; draftSignature = record.source_signature;
  workspaceFromDraft(record);
  $('input').value = record.input ?? ''; $('args').value = record.args ?? '[]'; $('prediction').value = record.prediction ?? '';
  draftCommands(record); switchFile(Object.hasOwn(files, record.active_file) ? record.active_file : Object.keys(files)[0]);
  loadingLesson = false; renderDraftNotice(); workspaceStatus(); saveDraft();
  toast('已恢复旧版草稿；还原可回到新版原例。');
}
async function request(url, options = {}) {
  const response = await fetch(url, options);
  if (!response.ok) {
    let message = `本机服务返回 ${response.status}`;
    try { const result = await response.json(); message = result.error || result.message || message; } catch { /* Keep the HTTP status if response is not JSON. */ }
    throw new Error(message);
  }
  return response;
}
function post(url, body, signal) { return request(url, {method: 'POST', headers: {'Content-Type': 'application/json'}, body: JSON.stringify(body), signal}); }
function busy(value) {
  $('cancel').hidden = !value;
  for (const id of ['check', 'run', 'test']) $(id).disabled = value;
  $('run-challenge').disabled = value;
  $('workbench').setAttribute('aria-busy', String(value));
}
function cancel(message) {
  clearTimeout(checkTimer);
  if (!active) return;
  const task = active;
  active = null;
  task.controller.abort();
  // Cancellation has its own request: aborting the HTTP response cannot stop Rust.
  post('/api/cancel', {id: task.id}).catch(error => toast('停止请求失败：' + error.message));
  busy(false);
  if (task.checkOnly) text('syntax-status', message || '检查已停止');
  else text('run-status', message || '已停止');
}
function changed() {
  revision++;
  cancel('代码已修改，旧任务已停止');
  diagnostics = [];
  $('diagnostic-list').replaceChildren();
  text('syntax-status', '代码已修改，等待检查');
  text('run-status', '');
  text('output', '运行当前代码后查看实际输出。');
  $('runtime-error').hidden = true;
  clearCommandReceipts();
}
function scheduleCheck() {
  clearTimeout(checkTimer);
  if ($('automatic').checked && lesson) checkTimer = setTimeout(() => execute('check'), 700);
}
const editor = new LessonEditor($('editor'), $('highlight'), $('gutter'), {
  onEdit: () => { if (readonlyFile(currentFile)) { editor.value = readonlySources[currentFile]; paint(); return; } files[currentFile] = editor.value; changed(); paint(); saveDraft(); scheduleCheck(); },
  onLine: line => locateExplanation(line),
  onRun: () => executeLesson(),
});

function actionName(action) { return {run: '运行', test: '测试', 'doc-test': '文档测试', check: '检查'}[action] || '运行'; }
function declaredAction() { return workspaceMode === 'challenge' ? lesson.challenge?.test_action || 'test' : lesson?.action || 'run'; }
function executeLesson() { return execute(declaredAction(), true); }
function workspaceStatus() {
  text('run', '▶ ' + actionName(declaredAction()));
  $('run').title = '执行当前工程的 ' + declaredAction() + ' 入口';
  if (lesson?.challenge) text('challenge-status', workspaceMode === 'challenge' ? `当前为练习工程草稿。验收执行 ${lesson.challenge.test_action || 'test'}；标有“只读”的文件是验收入口。` : '当前为原例或原例草稿。加载起始代码后完成练习，再运行验收。');
}
function renderChallenge() {
  const challenge = lesson.challenge; $('challenge').hidden = !challenge;
  text('challenge-goal', challenge?.goal); text('challenge-hint', challenge?.hint);
  $('load-starter').disabled = !challenge?.source_files?.[challenge.entry];
  $('reference-files').replaceChildren(...Object.entries(challenge ? lesson.source_files : {}).map(([path, source]) => {
    const detail = node('details'); detail.open = path === challenge.entry;
    const pre = node('pre', source); pre.dataset.file = path;
    detail.append(node('summary', path), pre); return detail;
  }));
  $('challenge-reference').open = false; $('challenge-reference').hidden = true; $('show-reference').setAttribute('aria-expanded', 'false');
  workspaceStatus();
}
function loadStarter() {
  if (loadingLesson) return;
  const challenge = lesson.challenge; if (!challenge?.source_files?.[challenge.entry]) { toast('当前课节尚未提供完整起始工程。'); return; }
  saveDraft(); loadingLesson = true; changed(); files = {...challenge.source_files}; currentFile = '';
  draftSignature = sourceSignature(lesson.source_files);
  workspaceFromDraft({workspace_mode: 'challenge', challenge_signature: challengeSignature()}); draftCommands();
  $('input').value = challenge.input ?? lesson.input ?? ''; $('args').value = JSON.stringify(challenge.args ?? lesson.args ?? []); $('prediction').value = '';
  switchFile(challenge.entry); loadingLesson = false; renderDraftNotice(); workspaceStatus(); saveDraft(); scheduleCheck();
  toast('已加载完整起始工程；验收入口只读，当前练习会保存在本浏览器。');
}
function runChallenge() { if (lesson?.challenge) return execute(lesson.challenge.test_action || 'test', true); }
function operationLabel(operation) {
  const args = values => (values || []).map(value => /^[\w./:=+-]+$/.test(value) ? value : JSON.stringify(value)).join(' ');
  if (Array.isArray(operation.command)) return args(operation.command);
  if (typeof operation.command === 'string') return operation.command;
  if (operation.action === 'cargo') return 'cargo ' + args(operation.args) + (operation.args?.[0] === 'run' ? '（网页：构建后直接执行产物）' : '');
  if (operation.action === 'write') return '写入 ' + operation.file + (operation.from_file ? ' ← 当前文件 ' + operation.from_file : '');
  if (operation.action === 'assert-file') return '检查' + (operation.artifact ? '构建产物 ' : '项目文件 ') + operation.file;
  if (operation.action === 'run-binary') return '运行已构建的程序' + (operation.args?.length ? ' ' + args(operation.args) : '');
  return operation.action || '课程操作';
}
function clearCommandReceipts() {
  $('command-results').replaceChildren(); $('command-receipts').hidden = true; $('command-receipts').open = false;
}
function renderCommands() {
  $('course-commands').hidden = !currentCommands.length;
  $('command-list').replaceChildren(...currentCommands.map(operation => {
    const item = node('li'); item.append(node('pre', operationLabel(operation)));
    if (operation.cwd !== undefined) item.append(node('p', '工作目录：' + operation.cwd));
    if (operation.action === 'write' && Object.hasOwn(operation, 'content')) item.append(node('pre', operation.content));
    if (operation.action === 'assert-file' && operation.contains?.length) item.append(node('p', '应包含：' + JSON.stringify(operation.contains)));
    return item;
  }));
}
function resetCommands() { currentCommands = structuredClone(lesson.commands || []); renderCommands(); clearCommandReceipts(); }
function renderCommandReceipts(receipts) {
  if (!receipts?.length) { clearCommandReceipts(); return; }
  $('command-results').replaceChildren(...receipts.map((receipt, index) => {
    const detail = node('details');
    const success = receipt.status === 'complete' && receipt.exit_code === 0;
    const state = receipt.status === 'timeout' ? '超时' : receipt.status === 'canceled' ? '已停止' : receipt.status === 'output_limit' ? '输出达到上限' : success ? '完成' : '失败';
    detail.open = !success || index === 0;
    const summary = node('summary', `${index + 1}. ${operationLabel(receipt)} · ${state}`, success ? 'success' : 'failure');
    summary.style.overflowWrap = 'anywhere';
    detail.append(summary, node('p', `状态：${receipt.status ?? '未提供'} · 退出码：${receipt.exit_code ?? '未提供'}`));
    if (receipt.cwd !== undefined) detail.append(node('p', '工作目录：' + receipt.cwd));
    if (receipt.file !== undefined) { const file = node('pre', '文件：' + receipt.file); detail.append(file); }
    if (receipt.exists !== undefined) detail.append(node('p', '文件存在：' + (receipt.exists ? '是' : '否')));
    if (receipt.contents_match !== undefined) detail.append(node('p', '内容检查：' + (receipt.contents_match ? '通过' : '未通过')));
    if (receipt.stdout) detail.append(node('p', '标准输出'), node('pre', receipt.stdout));
    if (receipt.stderr) detail.append(node('p', '标准错误'), node('pre', receipt.stderr, 'failure'));
    return detail;
  }));
  $('command-receipts').hidden = false; $('command-receipts').open = true;
}

function diagnosticFile(file) {
  if (!file) return currentFile;
  const normalized = file.replaceAll('\\', '/');
  return Object.keys(files).find(path => normalized === path || normalized.endsWith('/' + path)) || null;
}
function paint() {
  editor.paint(focusedLine, diagnostics.filter(item => diagnosticFile(item.file) === currentFile && item.level === 'error').map(item => Number(item.line)));
}
function renderTabs() {
  $('file-tabs').replaceChildren(...Object.keys(files).map((path, index) => {
    const button = node('button', path + (readonlyFile(path) ? ' · 只读' : '')); button.type = 'button'; button.dataset.file = path;
    button.id = 'file-tab-' + index;
    button.setAttribute('role', 'tab'); button.setAttribute('aria-controls', 'editor-stack');
    button.setAttribute('aria-selected', String(path === currentFile));
    button.tabIndex = path === currentFile ? 0 : -1;
    button.addEventListener('click', () => switchFile(path));
    button.addEventListener('keydown', event => {
      const paths = Object.keys(files);
      let next;
      if (event.key === 'ArrowRight') next = (index + 1) % paths.length;
      if (event.key === 'ArrowLeft') next = (index - 1 + paths.length) % paths.length;
      if (event.key === 'Home') next = 0;
      if (event.key === 'End') next = paths.length - 1;
      if (next !== undefined) { event.preventDefault(); switchFile(paths[next]); $('file-tabs').children[next].focus(); }
    });
    return button;
  }));
  $('editor-stack').setAttribute('aria-labelledby', 'file-tab-' + Object.keys(files).indexOf(currentFile));
}
function switchFile(path) {
  if (!Object.hasOwn(files, path)) return;
  if (currentFile) files[currentFile] = editor.value;
  currentFile = path; focusedLine = 0; editor.value = files[path];
  $('editor').readOnly = readonlyFile(path);
  $('editor').setAttribute('aria-label', path.endsWith('.toml') ? 'Cargo 配置 ' + path : 'Rust 源码 ' + path);
  renderTabs(); paint();
  saveDraft();
}
function locateStep(index, select = true) {
  const step = lesson.steps[index];
  if (!step?.focus) return;
  const target = step.focus;
  switchFile(target.file || lesson.entry);
  const line = editor.lineFor(target.needle);
  const detail = $('steps').children[index];
  detail.open = true;
  if (!line) { text('step-position', '当前代码中已找不到这一处；还原后可重新定位。'); return; }
  focusedLine = line; paint(); editor.reveal(line, select);
  text('step-position', `${currentFile} · 第 ${line} 行 · ${step.title}`);
}
function locateExplanation(line) {
  if (!lesson) return;
  const candidates = lesson.steps.map((step, index) => {
    if ((step.focus?.file || lesson.entry) !== currentFile) return null;
    const start = editor.lineFor(step.focus?.needle);
    return start ? {index, start} : null;
  }).filter(Boolean).sort((a, b) => a.start - b.start);
  const nearest = candidates.filter(item => item.start <= line).at(-1) || candidates[0];
  focusedLine = line; paint();
  if (nearest) {
    const detail = $('steps').children[nearest.index]; detail.open = true;
    text('step-position', `${currentFile} · 第 ${line} 行 · ${lesson.steps[nearest.index].title}`);
    detail.classList.add('located');
    for (const other of $('steps').children) if (other !== detail) other.classList.remove('located');
  } else text('step-position', `${currentFile} · 第 ${line} 行 · 本行没有对应讲解`);
}
function updateProgress() {
  const count = ordered.filter(id => completed.has(id)).length;
  text('progress-text', `${count} / ${ordered.length} 已学`);
  $('progress').max = ordered.length || 1; $('progress').value = count;
  for (const link of $('lesson-list').querySelectorAll('.lesson-link')) {
    const done = completed.has(link.dataset.id); link.classList.toggle('done', done);
    link.querySelector('.lesson-state').textContent = done ? '✓' : '';
    link.setAttribute('aria-label', (done ? '已学 · ' : '') + link.querySelector('.nav-title').textContent);
  }
  if (lesson) {
    const done = completed.has(lesson.id); const last = ordered.indexOf(lesson.id) === ordered.length - 1;
    text('mark-complete', last ? done ? '已学 ✓' : '标记已学' : done ? '已学 ✓ · 下一节' : '标记已学并下一节');
    $('mark-complete').disabled = last && done;
  }
}
function saveProgress() { try { localStorage.setItem(progressKey, JSON.stringify([...completed])); } catch { toast('浏览器未允许保存进度，本次页面仍会保留。'); } updateProgress(); }
function completeAndNext() {
  if (!lesson || loadingLesson) return;
  completed.add(lesson.id); saveProgress();
  if (ordered.indexOf(lesson.id) < ordered.length - 1) navigate(1);
}
function renderNavigation() {
  const fragment = document.createDocumentFragment();
  for (const [domainIndex, domain] of course.domains.entries()) {
    const domainNumber = String(domainIndex + 1).padStart(2, '0');
    const group = node('details', undefined, 'domain-group'); group.dataset.domain = domain.id;
    const heading = node('summary'); heading.append(node('span', domainNumber, 'domain-number'), node('span', domain.title), node('small', domain.lessons.length));
    group.append(heading);
    // 目录按正式课序展开；已重整章的连续性由课件验证器检查。
    const segments = [];
    for (const id of domain.lessons) {
      const item = course.lessons[id]; if (!item) continue;
      const category = item.category || '知识点';
      if (segments.at(-1)?.category !== category) {
        segments.push({category, lessons: []});
      }
      segments.at(-1).lessons.push(item);
    }
    for (const [segmentIndex, {category, lessons}] of segments.entries()) {
      const categoryNumber = domainNumber + '.' + String(segmentIndex + 1).padStart(2, '0');
      const section = node('details', undefined, 'category-group'); section.dataset.category = category;
      const summary = node('summary'); summary.append(node('span', categoryNumber, 'category-number domain-number'), node('span', category)); section.append(summary);
      let topicSection = section, topicNumber = categoryNumber, topicIndex = 0, lessonIndex = 0, previousTopic;
      for (const item of lessons) {
        if (item.topic && item.topic !== previousTopic) {
          topicNumber = categoryNumber + '.' + String(++topicIndex).padStart(2, '0'); lessonIndex = 0;
          topicSection = node('details', undefined, 'topic-group'); topicSection.dataset.topic = item.topic;
          const heading = node('summary'); heading.append(node('span', topicNumber, 'domain-number'), node('span', item.topic));
          topicSection.append(heading); section.append(topicSection);
        }
        if (!item.topic) { topicSection = section; topicNumber = categoryNumber; }
        previousTopic = item.topic;
        const link = node('a', undefined, 'lesson-link'); link.href = '#' + item.id; link.dataset.id = item.id;
        const hierarchy = topicNumber + '.' + String(++lessonIndex).padStart(2, '0');
        link.dataset.search = [hierarchy, item.id, item.title, category, item.topic || '', domain.title, ...(item.rules || []).map(rule => rule.text)].join(' ').toLocaleLowerCase();
        const number = node('span', hierarchy, 'nav-number domain-number'); number.style.whiteSpace = 'nowrap';
        link.append(node('span', '', 'lesson-state'), number, node('span', item.title, 'nav-title'));
        link.addEventListener('click', () => { if (lesson?.id === item.id) selectLesson(item.id); setNav(false); });
        topicSection.append(link);
      }
      group.append(section);
    }
    fragment.append(group);
  }
  $('lesson-list').replaceChildren(fragment); updateProgress();
  $('expand-all').disabled = false; $('collapse-all').disabled = false;
}
function setNavigationExpanded(open) {
  for (const group of $('lesson-list').querySelectorAll('details')) group.open = open;
  toast(open ? '已展开全部目录，搜索条件保持不变。' : '已折叠全部目录，当前课节保持不变。');
}
function filterNavigation() {
  const query = $('search').value.trim().toLocaleLowerCase(); let visible = 0;
  for (const group of $('lesson-list').children) {
    let domainVisible = false;
    for (const category of group.querySelectorAll('.category-group')) {
      let categoryVisible = false;
      for (const link of category.querySelectorAll('.lesson-link')) { link.hidden = !!query && !link.dataset.search.includes(query); if (!link.hidden) { categoryVisible = true; visible++; } }
      for (const topic of category.querySelectorAll('.topic-group')) {
        const topicVisible = [...topic.querySelectorAll('.lesson-link')].some(link => !link.hidden);
        topic.hidden = !topicVisible; if (query) topic.open = topicVisible;
      }
      category.hidden = !categoryVisible; domainVisible ||= categoryVisible;
      if (query) category.open = categoryVisible;
    }
    group.hidden = !domainVisible; if (query) group.open = domainVisible;
  }
  text('search-status', query ? `${visible} 个匹配知识点` : `${course.domains.length} 个主题 · 按主题展开学习`);
  if (!query && lesson) revealNavigation(lesson.id);
}
function revealNavigation(id) {
  for (const link of $('lesson-list').querySelectorAll('.lesson-link')) {
    if (link.dataset.id === id) {
      link.setAttribute('aria-current', 'page');
      for (let parent = link.parentElement; parent !== $('lesson-list'); parent = parent.parentElement) {
        if (parent.tagName === 'DETAILS') parent.open = true;
      }
    } else link.removeAttribute('aria-current');
  }
}
async function selectLesson(id) {
  const target = course.redirects?.[id];
  if (target) {
    history.replaceState(null, '', '#' + target);
    toast('该课节已合并或移出目录，转到“' + course.lessons[target].title + '”。旧草稿仍保存在本浏览器。');
    id = target;
  }
  if (!course.lessons[id]) return;
  saveDraft(); loadingLesson = true;
  const load = ++lessonLoad;
  revision++; cancel('已切换课节，旧任务已停止');
  $('editor').disabled = true;
  $('restore').disabled = true;
  $('export').disabled = true;
  busy(true);
  if (!course.lessons[id].source_files) {
    text('lesson-title', '正在读取课节…');
    try {
      const current = await (await request('/api/lesson/' + encodeURIComponent(id))).json();
      if (load !== lessonLoad) return;
      course.lessons[id] = current;
    } catch (error) {
      if (load !== lessonLoad) return;
      loadingLesson = false; busy(false);
      $('editor').disabled = false;
      $('restore').disabled = false;
      $('export').disabled = false;
      text('lesson-title', lesson?.title || '课节读取失败');
      toast(error.message); return;
    }
  }
  lesson = course.lessons[id]; files = {...lesson.source_files}; currentFile = ''; focusedLine = 0; diagnostics = [];
  draftSignature = sourceSignature(lesson.source_files);
  const draft = draftState().drafts.filter(currentDraft).sort((a, b) => b.saved_at - a.saved_at)[0];
  if (draft) files = {...draft.files};
  workspaceFromDraft(draft);
  draftCommands(draft);
  const domain = course.domains.find(domain => domain.lessons.includes(id));
  text('lesson-number', `${String(ordered.indexOf(id) + 1).padStart(3, '0')} / ${ordered.length}`);
  text('domain-name', domain?.title); text('lesson-title', lesson.title); text('lesson-question', lesson.question);
  document.title = `${lesson.title} · Rust 交互教程`;
  $('prerequisites').replaceChildren(node('span', '先修：'));
  if (!lesson.prerequisites?.length) $('prerequisites').append('从本节开始即可');
  else for (const prerequisite of lesson.prerequisites) { const link = node('a', course.lessons[prerequisite]?.title || prerequisite); link.href = '#' + prerequisite; $('prerequisites').append(link); }
  $('steps').replaceChildren(...lesson.steps.map((step, index) => {
    const detail = node('details', undefined, 'step'); detail.open = index === 0;
    const summary = node('summary'); summary.append(node('span', String(index + 1), 'step-number'), node('span', step.title));
    const body = node('div', undefined, 'step-body'); body.append(node('p', step.text));
    if (step.focus) { const button = node('button', '定位代码 ↗', 'focus-button'); button.type = 'button'; button.dataset.focus = index; button.addEventListener('click', () => locateStep(index)); body.append(button); }
    detail.append(summary, body); return detail;
  }));
  text('step-position', '展开讲解，或点击代码行号双向定位。');
  const experiment = lesson.experiment;
  $('experiment').hidden = !experiment;
  text('experiment-file', experiment ? experiment.file || lesson.entry : '');
  text('experiment-from', experiment?.from ?? '');
  text('experiment-to', experiment?.to === '' ? '（删除，不插入代码）' : experiment?.to ?? '');
  text('experiment-prompt', experiment?.prompt); $('prediction').value = draft?.prediction ?? ''; $('variant-expected').open = false;
  text('experiment-expected', expectation(experiment?.expect));
  $('quiz').hidden = !lesson.quiz; text('quiz-question', lesson.quiz?.question); text('quiz-feedback', '');
  $('quiz-options').replaceChildren(...(lesson.quiz?.options || []).map((option, index) => {
    const button = node('button', undefined, 'quiz-option'); button.type = 'button'; button.append(node('span', String.fromCharCode(65 + index)), node('span', option));
    button.setAttribute('aria-pressed', 'false'); button.addEventListener('click', () => chooseQuiz(index)); return button;
  }));
  restoreQuiz();
  $('rules').replaceChildren(...(lesson.rules || []).map(rule => node('li', rule.text)));
  $('references').replaceChildren(...(lesson.references || []).map(reference => {
    const li = node('li'); const link = node('a', reference.title); link.href = reference.url; link.target = '_blank'; link.rel = 'noreferrer'; li.append(link); return li;
  }));
  $('lesson').querySelector('.references').open = false;
  $('input').value = draft?.input ?? lesson.input ?? ''; $('args').value = draft?.args ?? JSON.stringify(lesson.args || []);
  $('input-detail').open = false; $('workbench').querySelector('.expected').open = false;
  text('expected', lesson.expected); text('syntax-status', '尚未检查'); $('diagnostic-list').replaceChildren();
  text('run-status', ''); text('output', '运行当前代码后查看实际输出。'); $('runtime-error').hidden = true;
  $('test').hidden = Object.keys(files).length === 1 && lesson.action !== 'test';
  text('run', '▶ ' + actionName(declaredAction()));
  $('run').title = '执行本节声明的 ' + declaredAction() + ' 入口';
  $('previous').disabled = ordered.indexOf(id) === 0; $('next').disabled = ordered.indexOf(id) === ordered.length - 1;
  switchFile(draft?.active_file && Object.hasOwn(files, draft.active_file) ? draft.active_file : lesson.entry || Object.keys(files)[0]);
  loadingLesson = false;
  $('editor').disabled = false;
  $('restore').disabled = false;
  $('export').disabled = false;
  renderDraftNotice(); renderChallenge(); revealNavigation(id); updateProgress(); busy(false); scheduleCheck();
  $('lesson-panel').scrollTop = 0;
}
function expectation(expect) {
  if (!expect) return '运行后核对本节规则。';
  const lines = []; if (expect.exit_code !== undefined) lines.push('退出码：' + expect.exit_code);
  if (expect.diagnostic) lines.push('编译诊断：' + expect.diagnostic);
  if (expect.stdout !== undefined) lines.push('标准输出：\n' + expect.stdout);
  if (expect.stderr) lines.push('标准错误包含：' + expect.stderr);
  for (const [field, label] of [['stdout_contains', '标准输出应包含'], ['stderr_contains', '标准错误应包含'], ['warnings', '警告应包含']]) {
    if (expect[field] !== undefined) lines.push(label + '：\n' + (Array.isArray(expect[field]) ? expect[field].join('\n') : String(expect[field])));
  }
  return lines.join('\n');
}
function payload(action, includeCommands = action !== 'check') {
  saveDraft();
  files[currentFile] = editor.value;
  restoreReadonlyFiles();
  let args;
  try { args = JSON.parse($('args').value || '[]'); } catch { throw new Error('程序参数应填写 JSON 字符串数组，例如 ["--top", "3"]。'); }
  if (!Array.isArray(args) || args.some(value => typeof value !== 'string')) throw new Error('程序参数中的每项都应是字符串。');
  const body = {id: crypto.randomUUID(), files: {...files}, action, profile: lesson.profile || 'std', input: $('input').value, args};
  if (includeCommands && currentCommands.length) body.commands = structuredClone(currentCommands);
  return body;
}
function renderDiagnostics(result) {
  diagnostics = result.diagnostics || [];
  $('diagnostic-list').replaceChildren(...diagnostics.map(item => {
    const li = node('li', undefined, item.level === 'error' ? 'failure' : '');
    const location = item.line ? `${item.file || currentFile}:${item.line}:${item.column || 1}` : '';
    const message = [item.code, item.message].filter(Boolean).join(' · ');
    if (item.line && diagnosticFile(item.file)) {
      const button = node('button', location + ' · ' + message); button.type = 'button';
      button.addEventListener('click', () => { switchFile(diagnosticFile(item.file)); focusedLine = Number(item.line); paint(); editor.reveal(focusedLine, true); text('step-position', `${currentFile} · 第 ${focusedLine} 行 · ${item.code || '编译诊断'}`); });
      li.append(button);
    } else li.append(message);
    return li;
  })); paint();
}
async function execute(action, includeCommands = action !== 'check') {
  if (!lesson || loadingLesson) return;
  clearTimeout(checkTimer); cancel('已启动新任务');
  let body;
  try { body = payload(action, includeCommands); } catch (error) { toast(error.message); return; }
  const checkOnly = action === 'check' && !body.commands;
  const task = {id: body.id, action, checkOnly, revision, controller: new AbortController()}; active = task; busy(true);
  const statusId = checkOnly ? 'syntax-status' : 'run-status';
  text(statusId, body.commands ? '正在按顺序执行项目操作…' : checkOnly ? '正在检查…' : `正在编译与${actionName(action)}…`);
  clearCommandReceipts();
  if (!checkOnly) { text('output', ''); $('runtime-error').hidden = true; }
  try {
    const result = await (await post('/api/run', body, task.controller.signal)).json();
    if (active !== task || revision !== task.revision) return;
    renderDiagnostics(result);
    renderCommandReceipts(result.commands);
    const success = result.status === 'complete' && result.exit_code === 0;
    const failedCommand = result.commands?.some(receipt => receipt.exit_code !== 0 || receipt.status !== 'complete');
    const status = result.status === 'timeout' ? '超时，程序已停止' : result.status === 'canceled' ? '已停止' : result.status === 'output_limit' ? '输出达到上限，程序已停止' : failedCommand ? '项目操作失败' : success ? checkOnly ? '检查通过' : '完成' : result.phase === 'commands' ? '项目操作失败' : result.phase === 'compile' || result.phase === 'check' ? '编译失败' : action === 'test' || action === 'doc-test' ? '测试失败' : '运行失败';
    text(statusId, status + (result.seconds !== undefined ? ` · ${Number(result.seconds).toFixed(2)} 秒` : ''));
    $(statusId).className = success ? 'success' : 'failure';
    if (!checkOnly) {
      text('output', result.stdout || ''); text('runtime-error', result.stderr || ''); $('runtime-error').hidden = !result.stderr;
      text('syntax-status', result.phase === 'commands' ? '项目操作已返回，详见逐步回执' : result.phase === 'compile' && !success ? '编译失败' : diagnostics.some(item => item.level === 'error') ? '存在编译错误' : '编译已完成');
    } else if (!success && !diagnostics.length && result.stderr) {
      $('diagnostic-list').append(node('li', result.stderr, 'failure'));
    }
  } catch (error) { if (active === task && error.name !== 'AbortError') { text(statusId, '请求失败：' + error.message); $(statusId).className = 'failure'; } }
  finally { if (active === task) { active = null; busy(false); } }
}
function restore() {
  loadingLesson = true; writeStored(draftPrefix + lesson.id, null);
  changed(); files = {...lesson.source_files}; currentFile = '';
  workspaceFromDraft();
  draftSignature = sourceSignature(lesson.source_files); draftCommands();
  $('input').value = lesson.input || ''; $('args').value = JSON.stringify(lesson.args || []); $('prediction').value = '';
  switchFile(lesson.entry || Object.keys(files)[0]); loadingLesson = false; renderDraftNotice(); renderChallenge();
  toast('已还原本节全部文件、输入、参数和操作序列；其他课节草稿仍保留。'); scheduleCheck();
}
function applyVariant() {
  if (loadingLesson) return;
  const experiment = lesson.experiment; if (!experiment) return;
  const path = experiment.file || lesson.entry;
  if (readonlyFile(path)) { toast('该文件是只读验收入口，请修改练习的主要源码。'); return; }
  if (!Object.hasOwn(files, path)) { toast('实验文件不存在：' + path); return; }
  files[currentFile] = editor.value;
  const original = files[path]; const from = experiment.from;
  const position = from ? original.indexOf(from) : -1;
  if (position < 0 || original.indexOf(from, position + from.length) >= 0) { toast('当前代码中实验替换位置不唯一；请先还原，再应用修改。'); return; }
  changed(); files[path] = original.slice(0, position) + experiment.to + original.slice(position + from.length);
  experimentApplied = true;
  currentCommands = structuredClone(experiment.commands ?? lesson.commands ?? []); renderCommands();
  // Do not write the old editor value back over the changed file.
  currentFile = ''; switchFile(path); focusedLine = editor.lineFor(experiment.to); paint(); if (focusedLine) editor.reveal(focusedLine, true);
  text('step-position', `${path} · 第 ${focusedLine} 行 · 实验修改已应用`); toast('已应用一处修改。运行后核对你的预测。'); scheduleCheck();
  saveDraft();
}
async function exportProject() {
  let body; try { body = payload(lesson.action || 'run'); } catch (error) { toast(error.message); return; }
  $('export').disabled = true; const version = revision;
  try {
    const response = await post('/api/export', body); const blob = await response.blob();
    const lockStatus = response.headers.get('X-Rust-Tutorial-Cargo-Lock');
    const guideName = response.headers.get('X-Rust-Tutorial-Run-Guide');
    const guideMessage = guideName ? ` 运行说明见 ${guideName}。` : '';
    if (version !== revision) { toast('导出期间代码发生变化，请重新导出当前项目。'); return; }
    const url = URL.createObjectURL(blob); const link = node('a'); link.href = url; link.download = lesson.id + '.zip';
    document.body.append(link); link.click(); link.remove(); setTimeout(() => URL.revokeObjectURL(url), 1000);
    if (lockStatus === 'included') {
      toast('已导出当前项目，包含 Cargo.lock。' + guideMessage);
    } else if (lockStatus === 'unverified') {
      toast('已导出当前项目并保留 Cargo.lock。离线锁定检查未通过，请检查 Cargo.toml、Cargo.lock 和本地依赖。' + guideMessage);
    } else {
      toast('已导出当前源码。Cargo.lock 未生成，请检查 Cargo.toml 和本地依赖。' + guideMessage);
    }
  } catch (error) { toast('导出失败：' + error.message); } finally { $('export').disabled = false; }
}
function setNav(open) {
  document.body.classList.toggle('nav-open', open);
  $('toggle-nav').setAttribute('aria-expanded', String(open));
  $('sidebar').inert = compactNavigation.matches && !open;
  if (open) $('search').focus();
}
const sidebarResizer = $('sidebar-resizer');
const layout = document.querySelector('.layout');
let sidebarDrag = null;
function resizeSidebar(width) {
  if (compactNavigation.matches) { stopSidebarResize(); return; }
  const style = getComputedStyle(layout);
  const maximum = Math.max(180, Math.floor(Math.min(420, layout.clientWidth - parseFloat(style.getPropertyValue('--lesson-min')) - parseFloat(style.getPropertyValue('--workbench-min')))));
  const current = parseFloat(style.getPropertyValue('--sidebar-width')) || parseFloat(style.getPropertyValue('--sidebar-default'));
  const next = Math.round(Math.max(180, Math.min(maximum, width ?? current)));
  if (width !== undefined || layout.style.getPropertyValue('--sidebar-width') || next !== current) layout.style.setProperty('--sidebar-width', next + 'px');
  sidebarResizer.setAttribute('aria-valuemax', String(maximum));
  sidebarResizer.setAttribute('aria-valuenow', String(next));
  sidebarResizer.setAttribute('aria-valuetext', next + ' 像素');
}
function stopSidebarResize() {
  const drag = sidebarDrag;
  sidebarDrag = null;
  document.body.classList.remove('resizing-sidebar');
  if (drag && sidebarResizer.hasPointerCapture(drag.id)) sidebarResizer.releasePointerCapture(drag.id);
}
sidebarResizer.addEventListener('pointerdown', event => {
  if (compactNavigation.matches || event.button !== 0 || !event.isPrimary) return;
  event.preventDefault();
  sidebarResizer.focus();
  sidebarDrag = {id: event.pointerId, x: event.clientX, width: $('sidebar').getBoundingClientRect().width};
  sidebarResizer.setPointerCapture(event.pointerId);
  document.body.classList.add('resizing-sidebar');
});
sidebarResizer.addEventListener('pointermove', event => {
  if (sidebarDrag?.id === event.pointerId) resizeSidebar(sidebarDrag.width + event.clientX - sidebarDrag.x);
});
for (const type of ['pointerup', 'pointercancel', 'lostpointercapture']) sidebarResizer.addEventListener(type, event => {
  if (sidebarDrag?.id === event.pointerId) stopSidebarResize();
});
sidebarResizer.addEventListener('keydown', event => {
  if (compactNavigation.matches || !['ArrowLeft', 'ArrowRight', 'Home', 'End'].includes(event.key)) return;
  event.preventDefault();
  const width = $('sidebar').getBoundingClientRect().width;
  resizeSidebar(event.key === 'Home' ? 180 : event.key === 'End' ? Infinity : width + (event.key === 'ArrowRight' ? 10 : -10));
});
window.addEventListener('resize', () => { stopSidebarResize(); resizeSidebar(); });
window.addEventListener('blur', stopSidebarResize);
resizeSidebar();
function navigate(offset) { if (loadingLesson) return; const target = ordered[ordered.indexOf(lesson.id) + offset]; if (target) location.hash = target; }
$('search').addEventListener('input', filterNavigation);
$('expand-all').addEventListener('click', () => setNavigationExpanded(true));
$('collapse-all').addEventListener('click', () => setNavigationExpanded(false));
$('toggle-nav').addEventListener('click', () => setNav(!$('toggle-nav').matches('[aria-expanded="true"]')));
$('close-nav').addEventListener('click', () => { setNav(false); $('toggle-nav').focus(); });
$('help').addEventListener('click', () => $('help-dialog').showModal());
$('check').addEventListener('click', () => execute('check', false)); $('run').addEventListener('click', executeLesson); $('test').addEventListener('click', () => execute('test', false));
$('cancel').addEventListener('click', () => cancel('已停止'));
$('automatic').addEventListener('change', () => { writeStored(settingsKey, {automatic: $('automatic').checked}); saveDraft(); if ($('automatic').checked) scheduleCheck(); else { clearTimeout(checkTimer); if (active?.checkOnly) cancel('自动检查已关闭'); } });
$('restore').addEventListener('click', restore); $('apply-variant').addEventListener('click', applyVariant); $('export').addEventListener('click', exportProject);
$('load-starter').addEventListener('click', loadStarter); $('run-challenge').addEventListener('click', runChallenge); $('restore-challenge').addEventListener('click', restore);
$('show-reference').addEventListener('click', () => { const show = $('challenge-reference').hidden; $('challenge-reference').hidden = !show; $('challenge-reference').open = show; $('show-reference').setAttribute('aria-expanded', String(show)); });
$('editor').addEventListener('keydown', event => { if ($('editor').readOnly && (event.key === 'Tab' || (event.key === 'Enter' && !event.ctrlKey && !event.metaKey))) { event.stopImmediatePropagation(); if (event.key === 'Enter') event.preventDefault(); } }, true);
$('input').addEventListener('input', () => { revision++; cancel('输入已修改，旧任务已停止'); text('run-status', '输入已修改，请重新运行'); saveDraft(); });
$('args').addEventListener('input', () => { revision++; cancel('参数已修改，旧任务已停止'); text('run-status', '参数已修改，请重新运行'); saveDraft(); });
$('prediction').addEventListener('input', saveDraft);
$('previous').addEventListener('click', () => navigate(-1)); $('next').addEventListener('click', () => navigate(1));
$('mark-complete').addEventListener('click', completeAndNext);
$('clear-progress').addEventListener('click', () => { completed.clear(); saveProgress(); toast('学习进度已清除。'); });
for (const [button, target] of [['show-editor', 'workbench'], ['show-lesson', 'lesson-panel']]) $(button).addEventListener('click', () => { setNav(false); $(target).scrollIntoView({block: 'start'}); });
window.addEventListener('hashchange', () => { if (course) { const id = decodeURIComponent(location.hash.slice(1)) || ordered[0]; if (course.lessons[id] || course.redirects?.[id]) selectLesson(id); } });
window.addEventListener('keydown', event => { if (event.key === 'Escape' && document.body.classList.contains('nav-open')) setNav(false); });
window.addEventListener('pagehide', () => { saveDraft(); if (active) navigator.sendBeacon('/api/cancel', new Blob([JSON.stringify({id: active.id})], {type: 'application/json'})); });
compactNavigation.addEventListener('change', () => setNav(false));
setNav(false);
const settings = readStored(settingsKey, {});
if (typeof settings.automatic === 'boolean') $('automatic').checked = settings.automatic;

async function start() {
  try {
    course = await (await request('/api/course?summary=1')).json(); ordered = course.domains.flatMap(domain => domain.lessons).filter(id => course.lessons[id]);
    if (!ordered.length) throw new Error('尚未找到正式课节。');
    renderNavigation(); filterNavigation();
    const target = decodeURIComponent(location.hash.slice(1)); await selectLesson(course.lessons[target] || course.redirects?.[target] ? target : ordered[0]);
    text('toolchain', '本机 Rust / Cargo');
    try {
      const info = await (await request('/api/info')).json();
      text('toolchain', [info.rustc, info.cargo].filter(Boolean).join(' · ') || '本机 Rust / Cargo');
      $('toolchain').title = $('toolchain').textContent;
    } catch (error) { text('toolchain', '工具链信息暂不可用'); $('toolchain').title = error.message; }
  } catch (error) { text('load-error', '课程加载失败：' + error.message + '。请先启动 README 中的本机服务，再刷新页面。'); $('load-error').hidden = false; text('lesson-title', '暂时无法读取课程'); text('toolchain', '连接失败'); busy(false); }
}
start();
