import {LessonEditor} from './editor.js';
import {PythonRuntime} from './runtime.js';

const $ = id => document.getElementById(id);
const chapterPath = chapter => './content/' + chapter.directory + '/';
const formatNumber = value => String(value).padStart(2, '0');
let storageKey = 'numpy-interactive-v1';
let courseTitle = document.title;
const runtime = new PythonRuntime();
const sourceCache = new Map();
let chapters = [];
let lessons = [];
let byId = new Map();
let current;
let reference;
let step = 0;
let loading = 0;
let running = false;
let execution = 0;
let syntaxRequest = 0;
let syntaxTimer;
let syntaxIssue;
let restored;
let toastTimer;
let saved = {};

function record(value) {
  return value && typeof value === 'object' && !Array.isArray(value) ? value : {};
}
let completed = new Set();

function loadProgress(manifest) {
  storageKey = manifest.storageKey || storageKey;
  try {
    saved = record(JSON.parse(localStorage.getItem(storageKey) || '{}'));
  } catch { /* A blocked or corrupt store still permits reading the course. */ }
  saved.drafts = record(saved.drafts);
  saved.answers = record(saved.answers);
  completed = new Set(Array.isArray(saved.completed) ? saved.completed : []);
  $('automatic').checked = saved.automatic !== false;
}

function flash(text) {
  const toast = $('toast');
  toast.textContent = text;
  toast.hidden = false;
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => { toast.hidden = true; }, 3400);
}

function persist() {
  try {
    localStorage.setItem(storageKey, JSON.stringify({...saved, completed: [...completed]}));
  } catch { flash('浏览器无法保存本次学习记录。'); }
}

async function checkedFetch(url) {
  const response = await fetch(url);
  if (!response.ok) throw new Error('无法读取 ' + url);
  return response;
}

const jsonAt = async url => (await checkedFetch(url)).json();
const textAt = async url => (await checkedFetch(url)).text();
const node = (tag, text, css) => {
  const element = document.createElement(tag);
  if (text !== undefined) element.textContent = text;
  if (css) element.className = css;
  return element;
};

function lessonLink(lesson) {
  const link = node('a', lesson.title);
  link.href = '#' + lesson.id;
  return link;
}

function currentAnchor() {
  return location.hash.slice(1);
}

function goTo(id) {
  if (id && byId.has(id) && currentAnchor() !== id) location.hash = id;
}

function displayOutline() {
  const query = $('search').value.trim().toLowerCase();
  const nav = $('outline');
  const opened = new Set(Array.from(nav.querySelectorAll('details[open]'), entry => entry.dataset.chapter));
  const fragment = document.createDocumentFragment();
  for (const chapter of chapters) {
    const found = chapter.lessons.filter(lesson =>
      (chapter.title + ' ' + lesson.title + ' ' + lesson.question + ' ' + lesson.id + ' ' + lesson.number).toLowerCase().includes(query));
    if (!found.length) continue;
    const group = node('details');
    group.dataset.chapter = chapter.directory;
    group.open = Boolean(query || opened.has(chapter.directory) || current?.chapter === chapter);
    const summary = node('summary');
    summary.title = chapter.summary;
    summary.append(node('span', formatNumber(chapter.number) + ' ' + chapter.title),
      node('span', chapter.lessons.length, 'chapter-count'));
    group.append(summary);
    for (const lesson of found) {
      const link = lessonLink(lesson);
      link.className = 'lesson-link';
      link.textContent = '';
      link.classList.toggle('active', lesson === current);
      if (lesson === current) link.setAttribute('aria-current', 'page');
      link.append(node('span', lesson.number, 'ordinal'), node('span', lesson.title));
      if (completed.has(lesson.id)) link.append(node('span', '✓', 'done'));
      link.addEventListener('click', () => showMenu(false));
      group.append(link);
    }
    fragment.append(group);
  }
  if (!fragment.childNodes.length) fragment.append(node('p', '未找到对应课节。', 'muted'));
  nav.replaceChildren(fragment);
  const count = lessons.filter(lesson => completed.has(lesson.id)).length;
  $('progress').max = lessons.length || 1;
  $('progress').value = count;
  $('progress-label').textContent = count + ' / ' + lessons.length;
}

function showMenu(open) {
  $('sidebar').classList.toggle('open', open);
  $('menu').setAttribute('aria-expanded', String(open));
}

function paintCode() {
  editor.paint(editor.lineFor(current?.steps[step]?.focus), syntaxIssue?.line || 0);
}

function setStep(index, reveal) {
  step = index;
  $('step-position').textContent = (step + 1) + ' / ' + current.steps.length;
  const cards = current.steps.map((item, i) => {
    const card = node('div', undefined, 'step' + (step === i ? ' active' : ''));
    const button = node('button');
    const text = node('p', item.explanation);
    button.type = 'button';
    button.setAttribute('aria-expanded', String(step === i));
    text.hidden = step !== i;
    button.append(node('span', i + 1, 'step-index'), node('span', item.title));
    button.addEventListener('click', () => {
      setStep(i, true);
      $('steps').children[i].querySelector('button').focus({preventScroll: true});
    });
    card.append(button, text);
    return card;
  });
  $('steps').replaceChildren(...cards);
  paintCode();
  if (reveal) editor.reveal(editor.lineFor(current.steps[step].focus));
}

function displayQuiz() {
  const quiz = current.quiz;
  const revision = quiz.revision ?? 1;
  const stored = saved.answers[current.id];
  const choice = stored?.revision === revision ? stored.choice : undefined;
  const buttons = quiz.choices.map((label, i) => {
    const button = node('button', label);
    button.type = 'button';
    button.setAttribute('aria-pressed', String(i === choice));
    if (i === choice) button.className = i === quiz.answer ? 'chosen' : 'incorrect';
    button.addEventListener('click', () => {
      saved.answers[current.id] = {revision, choice: i};
      persist();
      displayQuiz();
      $('quiz-options').children[i].focus({preventScroll: true});
    });
    return button;
  });
  $('quiz-question').textContent = quiz.question;
  $('quiz-options').replaceChildren(...buttons);
  $('quiz-feedback').textContent = choice === undefined ? '' :
    (choice === quiz.answer ? '答对了。' : '再核对一下。') + quiz.explanation;
}

function updateControls() {
  const idle = Boolean(current && reference) && !running;
  $('run').disabled = $('check').disabled = $('run-cases').disabled = !idle;
  $('cancel').hidden = !running;
  $('run').hidden = running;
}

function clearOutput(text, status = '') {
  $('output').textContent = text;
  $('run-status').textContent = status;
  $('runtime-error').hidden = true;
}

function invalidateRun(status = '') {
  ++execution;
  if (running) runtime.cancel();
  running = false;
  clearOutput('运行代码后查看实际输出。', status);
  $('case-results').replaceChildren();
  updateControls();
}

function clearSyntax(text) {
  clearTimeout(syntaxTimer);
  ++syntaxRequest;
  syntaxIssue = undefined;
  $('syntax-line').hidden = true;
  $('syntax-status').textContent = text;
  $('syntax-status').dataset.state = '';
  paintCode();
}

function scheduleCheck() {
  clearSyntax($('automatic').checked ? '等待检查当前代码' : '可手动检查语法');
  if ($('automatic').checked && !running && reference) {
    syntaxTimer = setTimeout(checkSyntax, 450);
  }
}

async function checkSyntax() {
  if (!reference || running) return;
  const code = editor.value;
  const lesson = current;
  const id = ++syntaxRequest;
  clearTimeout(syntaxTimer);
  $('syntax-status').textContent = '正在检查语法';
  try {
    const {diagnostic} = await runtime.request('check', code);
    if (syntaxRequest !== id || current !== lesson || editor.value !== code) return;
    syntaxIssue = diagnostic;
    $('syntax-status').textContent = diagnostic ? diagnostic.type + ' · ' + diagnostic.message : '语法检查通过';
    $('syntax-status').dataset.state = diagnostic ? 'error' : 'ok';
    $('syntax-line').hidden = !diagnostic?.line;
    if (diagnostic?.line) $('syntax-line').textContent = '第 ' + diagnostic.line + ' 行';
    paintCode();
  } catch (error) {
    if (syntaxRequest === id && error.name !== 'AbortError') $('syntax-status').textContent = '检查未完成 · ' + error.message;
  }
}

function saveDraft() {
  if (!current || !reference) return;
  if (editor.value === reference.code && $('input').value === reference.input) delete saved.drafts[current.id];
  else saved.drafts[current.id] = {code: editor.value, input: $('input').value};
  persist();
}

function onEdit() {
  if (!reference) return;
  invalidateRun('当前代码已更改');
  saveDraft();
  scheduleCheck();
}

let editor = new LessonEditor($('editor'), $('highlight'), $('gutter'), {
  onEdit,
  onLine: line => {
    const match = current?.steps.findIndex(item => editor.lineFor(item.focus) === line);
    if (match >= 0) setStep(match, false);
    editor.reveal(line, true);
  },
  onRun: () => { if (!running) runCode(); },
});

async function lessonFiles(lesson) {
  if (!sourceCache.has(lesson.id)) {
    const path = chapterPath(lesson.chapter) + 'examples/' + lesson.id;
    sourceCache.set(lesson.id, Promise.all([
      textAt(path + '.py'), textAt(path + '.out'),
      lesson.challenge ? textAt(path + '.starter.py') : Promise.resolve(''),
    ]).then(([code, output, starter]) => ({
      code, output, starter, input: lesson.challenge?.cases[0].input ?? '',
    })).catch(error => {
      sourceCache.delete(lesson.id);
      throw error;
    }));
  }
  return sourceCache.get(lesson.id);
}

async function loadLesson(id) {
  const lesson = byId.get(id) || lessons[0];
  if (!lesson) return;
  const ticket = ++loading;
  invalidateRun();
  reference = undefined;
  clearSyntax('正在加载课节');
  restored = undefined;
  $('undo-restore').hidden = true;
  $('lesson-error').hidden = true;
  $('lesson-content').hidden = true;
  $('editor').disabled = true;
  editor.value = '';
  $('input').disabled = true;
  $('input').value = '';
  paintCode();
  $('expected').textContent = '';
  updateControls();
  try {
    const files = await lessonFiles(lesson);
    if (ticket !== loading) return;
    current = lesson;
    reference = files;
    const draft = saved.drafts[lesson.id];
    editor.value = draft?.code ?? files.code;
    $('input').value = draft?.input ?? files.input;
    $('editor').disabled = false;
    $('input').disabled = false;
    $('input-detail').open = Boolean($('input').value);
    $('expected').textContent = files.output;
    $('lesson-number').textContent = lesson.number;
    $('chapter-name').textContent = lesson.chapter.title;
    $('lesson-title').textContent = lesson.title;
    $('lesson-question').textContent = lesson.question;
    const prerequisites = (lesson.prerequisites || []).map(id => lessonLink(byId.get(id)));
    $('prerequisites').replaceChildren(...(prerequisites.length
      ? [node('span', '建议先学'), ...prerequisites] : []));
    $('experiment-prompt').textContent = lesson.experiment.prompt;
    if ($('experiment-result')) {
      const result = lesson.experiment.error || lesson.experiment.output;
      $('experiment-result').hidden = !result;
      $('experiment-result').open = false;
      $('experiment-expected').textContent = result || '';
    }
    $('challenge').hidden = !lesson.challenge;
    $('challenge-goal').textContent = lesson.challenge?.goal ?? '';
    $('challenge-hint').textContent = lesson.challenge?.hint ?? '';
    const refs = lesson.references.map(ref => {
      const li = node('li');
      const link = node('a', ref.label);
      link.href = ref.url;
      link.target = '_blank';
      link.rel = 'noopener noreferrer';
      li.append(link);
      return li;
    });
    $('references').replaceChildren(...refs);
    $('previous').disabled = lesson.index === 0;
    $('complete').textContent = lesson.index < lessons.length - 1 ? '标记已学，继续 →' : '标记本节已学';
    $('lesson-content').hidden = false;
    document.title = lesson.title + ' · ' + courseTitle;
    setStep(0, false);
    displayQuiz();
    displayOutline();
    scheduleCheck();
    updateControls();
    if (scrollY) window.scrollTo({top:0});
  } catch (error) {
    if (ticket === loading) showLoadError(error);
  }
}

function showLoadError(error) {
  const container = $('lesson-error');
  container.replaceChildren(node('h1', '课件加载失败'), node('p', error.message + '。请通过本地 HTTP 服务打开教程。'));
  container.hidden = false;
}

async function engineReady() {
  const label = $('runtime-status');
  label.textContent = '正在加载本地运行环境';
  label.dataset.state = '';
  try {
    const {version} = await runtime.start();
    label.textContent = version;
    label.dataset.state = 'ready';
  } catch (error) {
    if (error.name !== 'AbortError') {
      label.textContent = '运行环境未就绪';
      label.dataset.state = 'error';
    }
    throw error;
  }
}

async function runCode(cases) {
  if (!reference || running) return;
  const id = ++execution;
  const code = editor.value;
  const input = $('input').value;
  running = true;
  clearSyntax('正在运行 · 暂停自动检查');
  clearOutput('', cases ? '正在验收' : '正在运行');
  $('case-results').replaceChildren();
  updateControls();
  try {
    await engineReady();
    if (execution !== id) return;
    if (cases) {
      let passed = 0;
      for (const item of cases) {
        const result = await runtime.request('run', code, item.input);
        if (execution !== id) return;
        const matches = !result.diagnostic && !result.stderr && result.output.trimEnd() === item.output.trimEnd();
        if (matches) passed++;
        const row = node('li', (matches ? '通过 · ' : '未通过 · ') + item.name);
        if (!matches) {
          const info = node('details');
          info.append(node('summary', '对照结果'),
            node('p', '预期\n' + item.output), node('p', '实际\n' + (result.diagnostic?.message || result.stderr || result.output), 'case-output'));
          row.append(info);
        }
        $('case-results').append(row);
      }
      $('output').textContent = '通过 ' + passed + ' / ' + cases.length + ' 个用例';
      $('run-status').textContent = passed === cases.length ? '验收通过' : '验收未通过';
    } else {
      const result = await runtime.request('run', code, input);
      if (execution !== id) return;
      $('output').textContent = result.output || '（无标准输出）';
      $('run-status').textContent = result.diagnostic ? '执行失败' : '运行完成';
      if (result.diagnostic || result.stderr) {
        $('runtime-error').textContent = [
          result.diagnostic && (result.diagnostic.type + (result.diagnostic.line ? ' · 第 ' + result.diagnostic.line + ' 行' : '') + ' · ' + result.diagnostic.message),
          result.stderr.trimEnd(),
        ].filter(Boolean).join('\n');
        $('runtime-error').hidden = false;
      }
    }
  } catch (error) {
    if (execution === id) clearOutput(error.message, '运行未完成');
  } finally {
    if (execution === id) {
      running = false;
      scheduleCheck();
      updateControls();
    }
  }
}

$('menu').addEventListener('click', () => showMenu(!$('sidebar').classList.contains('open')));
$('show-editor').addEventListener('click', () => $('workbench').scrollIntoView({block:'start'}));
$('show-lesson').addEventListener('click', () => $('steps-heading').scrollIntoView({block:'start'}));
$('search').addEventListener('input', displayOutline);
$('previous').addEventListener('click', () => goTo(lessons[current.index - 1]?.id));
$('complete').addEventListener('click', () => {
  completed.add(current.id);
  persist();
  displayOutline();
  if (current.index < lessons.length - 1) goTo(lessons[current.index + 1].id);
  else flash('已标记本节为已学。');
});
$('input').addEventListener('input', () => {
  invalidateRun('当前输入已更改');
  saveDraft();
  scheduleCheck();
});
$('apply-variant').addEventListener('click', () => {
  if (!reference) return;
  const {from, to} = current.experiment;
  const index = editor.value.indexOf(from);
  if (index < 0 || editor.value.lastIndexOf(from) !== index) {
    flash('当前代码没有唯一匹配的实验位置。可还原原例，或手动修改。');
    return;
  }
  editor.textarea.focus({preventScroll:true});
  editor.textarea.setSelectionRange(index, index + from.length);
  editor.insert(to);
  editor.reveal(editor.lineFor(to));
  if (innerWidth <= 620) $('workbench').scrollIntoView({block:'start'});
});
$('copy').addEventListener('click', async () => {
  if (!reference) return;
  try { await navigator.clipboard.writeText(editor.value); flash('已复制代码。'); }
  catch { editor.textarea.focus(); editor.textarea.select(); flash('已选中代码，可用复制快捷键。'); }
});
function replaceCode(code, input) {
  restored = {code: editor.value, input: $('input').value};
  $('undo-restore').hidden = false;
  editor.value = code;
  $('input').value = input;
  onEdit();
}
$('restore').addEventListener('click', () => {
  if (reference) replaceCode(reference.code, reference.input);
});
$('undo-restore').addEventListener('click', () => {
  if (!restored) return;
  editor.value = restored.code;
  $('input').value = restored.input;
  restored = undefined;
  $('undo-restore').hidden = true;
  onEdit();
});
$('check').addEventListener('click', checkSyntax);
$('automatic').addEventListener('change', () => {
  saved.automatic = $('automatic').checked;
  persist();
  scheduleCheck();
});
$('syntax-line').addEventListener('click', () => editor.reveal(syntaxIssue?.line, true));
$('run').addEventListener('click', () => runCode());
$('cancel').addEventListener('click', () => {
  invalidateRun('已停止');
  clearSyntax('可重新检查当前代码');
});
$('load-starter').addEventListener('click', () => {
  if (reference?.starter) {
    replaceCode(reference.starter, reference.input);
    if (innerWidth <= 620) $('workbench').scrollIntoView({block:'start'});
  }
});
$('run-cases').addEventListener('click', () => runCode(current.challenge?.cases));
window.addEventListener('hashchange', () => {
  if (byId.has(currentAnchor())) loadLesson(currentAnchor());
});

async function start() {
  updateControls();
  try {
    const manifest = await jsonAt('./content/course.json');
    courseTitle = manifest.title || courseTitle;
    loadProgress(manifest);
    chapters = await Promise.all(manifest.chapters.map(async (directory, index) => ({
      ...(await jsonAt('./content/' + directory + '/chapter.json')), directory, number:index + 1,
    })));
    let index = 0;
    for (const chapter of chapters) {
      chapter.lessons.forEach((lesson, i) => {
        lesson.chapter = chapter;
        lesson.number = formatNumber(chapter.number) + '.' + formatNumber(i + 1);
        lesson.index = index++;
      });
    }
    lessons = chapters.flatMap(chapter => chapter.lessons);
    byId = new Map(lessons.map(lesson => [lesson.id, lesson]));
    $('course-count').textContent = chapters.length + ' 章 · ' + lessons.length + ' 节';
    await loadLesson(currentAnchor());
    engineReady().catch(() => {});
  } catch (error) { showLoadError(error); }
}
start();
