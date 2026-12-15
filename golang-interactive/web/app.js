"use strict";

const byId = id => document.getElementById(id);
const editor = byId("editor");
const stdin = byId("stdin");
const highlight = byId("highlight");
const gutter = byId("gutter");
const steps = byId("steps");
const storageKey = "go-interactive-course-v1";
let state = {};
try {
  state = JSON.parse(localStorage.getItem(storageKey)) || {};
} catch {
  state = {};
}
state.drafts ??= {};
state.answers ??= {};
state.completed ??= {};
byId("auto").checked = state.auto !== false;

let course;
let order = [];
let active;
let activeID;
let focusLine;
let diagnosticLine;
let version = 0;
let timer;
let request;
let running = false;

function save() {
  try {
    localStorage.setItem(storageKey, JSON.stringify(state));
  } catch {
    // The current page remains usable if local storage is unavailable.
  }
}

function html(tag, text, className) {
  const element = document.createElement(tag);
  if (className) element.className = className;
  if (text !== undefined) element.textContent = text;
  return element;
}

function lessonLink(id, text) {
  const link = html("a", text);
  link.href = "#" + id;
  return link;
}

function buildCatalog() {
  const catalog = byId("catalog");
  const query = byId("search").value.trim().toLowerCase();
  const existingState = new Map([...catalog.querySelectorAll("details")].map(item => [item.dataset.number, item.open]));
  catalog.replaceChildren();
  for (const [themeIndex, theme] of course.themes.entries()) {
    const themeNumber = String(themeIndex + 1).padStart(2, "0");
    const group = html("details");
    group.dataset.number = themeNumber;
    group.append(html("summary", (themeIndex + 1) + " " + theme.title));
    let themeLessonCount = 0;
    for (const [categoryIndex, category] of theme.categories.entries()) {
      const number = themeNumber + "." + (categoryIndex + 1);
      const subsection = html("details", undefined, "category");
      subsection.dataset.number = number;
      subsection.append(html("summary", (categoryIndex + 1) + " " + category.title));
      for (const [lessonIndex, id] of category.lessons.entries()) {
        const lesson = course.lessons[id];
        const searchable = [id, lesson.title, theme.title, category.title, lesson.keywords].join(" ").toLowerCase();
        if (query && !searchable.includes(query)) continue;
        const link = lessonLink(id, (lessonIndex + 1) + " " + lesson.title);
        if (id === activeID) link.setAttribute("aria-current", "page");
        subsection.append(link);
      }
      subsection.open = Boolean(query || subsection.querySelector('[aria-current="page"]') || existingState.get(number));
      const lessonCount = subsection.childElementCount - 1;
      if (lessonCount) {
        subsection.firstElementChild.append(html("span", lessonCount + " 节", "catalog-count"));
        themeLessonCount += lessonCount;
        group.append(subsection);
      }
    }
    group.open = Boolean(query || group.querySelector('[aria-current="page"]') || existingState.get(themeNumber));
    if (themeLessonCount) {
      group.firstElementChild.append(html("span", themeLessonCount + " 节", "catalog-count"));
      catalog.append(group);
    }
  }
  if (!catalog.childElementCount) catalog.append(html("p", "没有找到匹配的课节。"));
}

function updateProgress() {
  const count = order.filter(id => state.completed[id]).length;
  byId("progress").max = order.length;
  byId("progress").value = count;
  byId("progress-label").textContent = "已学 " + count + " / " + order.length;
}

function toggleSidebar(open) {
  byId("sidebar").classList.toggle("mobile-open", open);
  byId("mobile-nav").setAttribute("aria-expanded", String(open));
}

function resetResult() {
  version += 1;
  clearTimeout(timer);
  request?.abort();
  request = undefined;
  running = false;
  diagnosticLine = undefined;
  for (const id of ["run", "check", "grade"]) byId(id).disabled = false;
  byId("run-status").textContent = "尚未运行";
  byId("stdout").textContent = "点击「运行」查看实际输出。";
  byId("diagnostics").hidden = true;
  byId("diagnostic-jump").hidden = true;
}

function showLesson(id, moveFocus) {
  if (!course.lessons[id] || id === activeID) return;
  activeID = id;
  active = course.lessons[id];
  resetResult();
  toggleSidebar(false);
  buildCatalog();
  updateProgress();
  let location;
  for (const theme of course.themes) {
    for (const category of theme.categories) {
      const li = category.lessons.indexOf(id);
      if (li >= 0) location = [li + 1, theme.title, category.title].join(" / ");
    }
  }
  byId("breadcrumb").textContent = location;
  byId("lesson-title").textContent = active.title;
  document.title = active.title + " · Go 互动教程";
  byId("intro").textContent = active.intro;
  const prerequisites = byId("prerequisites");
  prerequisites.replaceChildren();
  prerequisites.hidden = !active.prerequisites.length;
  if (active.prerequisites.length) {
    prerequisites.append("建议先学");
    for (const prior of active.prerequisites) prerequisites.append(lessonLink(prior, course.lessons[prior].title));
  }
  steps.replaceChildren();
  for (const [index, step] of active.steps.entries()) {
    const item = html("details", undefined, "step");
    item.open = index === 0;
    item.append(html("summary", step.title));
    const body = html("div", undefined, "step-body");
    const jump = html("button", "定位代码 ↗");
    jump.type = "button";
    jump.addEventListener("click", () => revealAnchor(step.anchor, step.title));
    body.append(html("p", step.text), jump);
    item.append(body);
    steps.append(item);
  }
  const single = active.experiment;
  byId("experiment").textContent = single.prompt;
  byId("experiment-result").open = false;
  byId("experiment-expected").textContent = single.output ??
    (single.runDiagnostic ? "运行失败信息包含 " + single.runDiagnostic : "编译诊断包含 " + single.diagnostic);
  byId("filename").textContent = active.mode === "test" ? "main_test.go" : "main.go";
  byId("challenge").hidden = !active.challenge;
  for (const id of ["challenge-details", "challenge-answer", "expected-details", "answer-details"]) byId(id).open = false;
  if (active.challenge) {
    byId("challenge-task").textContent = active.challenge.task;
    byId("challenge-hint").textContent = active.challenge.hint;
    byId("challenge-reference").textContent = active.source;
  }
  byId("question").textContent = active.quiz.question;
  byId("explanation").textContent = active.quiz.explanation;
  byId("reference").href = active.reference;
  byId("previous").disabled = id === order[0];
  byId("next").textContent = id === order.at(-1) ? "标为已学" : "标为已学并继续 →";
  byId("expected").textContent = active.expected || "（无标准输出）";
  const savedDraft = state.drafts[id];
  const draft = (savedDraft?.revision ?? 1) === (active.sourceRevision ?? 1) ? savedDraft : undefined;
  const initial = active.challenge?.starter ?? active.source;
  editor.value = draft?.source ?? initial;
  stdin.value = draft?.input ?? active.input;
  byId("input-details").open = Boolean(stdin.value);
  editor.setSelectionRange(0, 0);
  editor.scrollTop = 0;
  editor.scrollLeft = 0;
  focusLine = undefined;
  byId("focus-label").textContent = "点击讲解或代码行号定位";
  paintCode();
  showQuiz();
  if (moveFocus) {
    byId("lesson-title").focus({preventScroll: true});
    window.scrollTo(0, 0);
  }
}

function showQuiz() {
  const box = byId("answers");
  const feedback = byId("feedback");
  const answer = state.answers[activeID];
  const selected = answer?.revision === active.quiz.revision ? answer.index : undefined;
  box.replaceChildren();
  for (const [index, option] of active.quiz.options.entries()) {
    const button = html("button", option);
    button.type = "button";
    button.setAttribute("aria-pressed", String(index === selected));
    button.addEventListener("click", () => {
      state.answers[activeID] = {revision: active.quiz.revision, index};
      save();
      showQuiz();
      box.children[index]?.focus();
    });
    box.append(button);
  }
  feedback.hidden = selected === undefined;
  feedback.textContent = selected === active.quiz.correct ? "回答正确。" : "再试一次。可以展开解析核对原因。";
}

const tokens = /\/\/.*$|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|`[^`]*`|\b(?:package|import|func|type|struct|interface|var|const|if|else|for|range|switch|case|default|return|go|select|defer|break|continue|chan|make|append|len|cap|close|delete|nil|true|false)\b|\b\d[\d_]*(?:\.\d+)?\b/g;

function paintCode() {
  const code = document.createDocumentFragment();
  const numbers = document.createDocumentFragment();
  editor.value.split("\n").forEach((line, index) => {
    const lineNumber = index + 1;
    const selected = lineNumber === focusLine;
    const output = html("span", undefined, selected ? "line current-line" : "line");
    let from = 0;
    for (const match of line.matchAll(tokens)) {
      const token = match[0];
      const category = token.startsWith("//") ? "comment"
        : /^[`"']/.test(token) ? "string" : /^\d/.test(token) ? "number" : "key";
      output.append(line.slice(from, match.index), html("span", token, "token-" + category));
      from = match.index + token.length;
    }
    output.append(line.slice(from));
    code.append(output);
    const number = html("button", lineNumber, selected ? "current-line" : undefined);
    number.type = "button";
    number.dataset.line = lineNumber;
    number.setAttribute("aria-label", "第 " + lineNumber + " 行，定位讲解");
    numbers.append(number);
  });
  highlight.replaceChildren(code);
  gutter.replaceChildren(numbers);
  syncScroll();
}

function syncScroll() {
  highlight.scrollTop = editor.scrollTop;
  highlight.scrollLeft = editor.scrollLeft;
  gutter.scrollTop = editor.scrollTop;
}

function findAnchor(anchor, source = editor.value) {
  const offset = source.indexOf(anchor);
  if (offset < 0) return;
  const line = source.slice(0, offset).split("\n").length;
  return {offset, line};
}

function locate(location, description, length = 0) {
  focusLine = location.line;
  editor.focus({preventScroll: true});
  editor.setSelectionRange(location.offset, location.offset + length);
  byId("focus-label").textContent = "第 " + focusLine + " 行 · " + description;
  paintCode();
  const lineHeight = parseFloat(getComputedStyle(editor).lineHeight);
  const top = (focusLine - 1) * lineHeight;
  if (top < editor.scrollTop || top + lineHeight + 24 > editor.scrollTop + editor.clientHeight) {
    editor.scrollTop = Math.max(0, top - lineHeight * 2);
  }
  syncScroll();
  const rect = editor.getBoundingClientRect();
  if (rect.top < 0 || rect.bottom > innerHeight) editor.scrollIntoView({block: "nearest"});
}

function revealAnchor(anchor, description) {
  const position = findAnchor(anchor);
  if (position) locate(position, description, anchor.length);
  else byId("focus-label").textContent = "当前草稿中找不到这处代码，可还原后再试。";
}

function atLine(line) {
  const lines = editor.value.split("\n");
  if (line < 1 || line > lines.length) return;
  return {line, offset: lines.slice(0, line - 1).reduce((total, item) => total + item.length + 1, 0)};
}

gutter.addEventListener("click", event => {
  if (!event.target.dataset.line || !active) return;
  const line = Number(event.target.dataset.line);
  const match = active.steps.findIndex(step => findAnchor(step.anchor)?.line === line);
  if (match < 0) return locate(atLine(line), "这行没有单独的讲解");
  const item = steps.children[match];
  for (const step of steps.children) step.classList.toggle("active-step", step === item);
  item.open = true;
  locate(atLine(line), active.steps[match].title);
  item.querySelector("summary").focus({preventScroll: true});
  item.scrollIntoView({block: "nearest"});
});

function saveDraft(checkNow = true) {
  state.drafts[activeID] = {source: editor.value, input: stdin.value, revision: active.sourceRevision ?? 1};
  save();
  focusLine = undefined;
  byId("focus-label").textContent = "草稿已更新";
  resetResult();
  paintCode();
  if (checkNow && byId("auto").checked) timer = setTimeout(() => execute("check"), 950);
}

function experiment(apply) {
  const exp = active.experiment;
  const field = exp.target === "input" ? stdin : editor;
  const position = findAnchor(exp.before, field.value);
  if (!position) {
    byId("focus-label").textContent = "找不到实验的原始值，可先还原。";
    return;
  }
  if (apply) {
    field.setRangeText(exp.after, position.offset, position.offset + exp.before.length, "select");
    saveDraft(field === editor);
  }
  if (field === stdin) {
    byId("input-details").open = true;
    stdin.focus();
    stdin.setSelectionRange(position.offset, position.offset + (apply ? exp.after : exp.before).length);
    byId("focus-label").textContent = "标准输入 · 动手实验";
  } else {
    locate(position, "动手实验", (apply ? exp.after : exp.before).length);
  }
}

function diagnostic(title, text) {
  byId("diagnostic-title").textContent = title;
  byId("stderr").textContent = text;
  byId("diagnostics").hidden = !text;
  const line = text.match(/(?:\.\/|\b)main(?:_test)?\.go:(\d+)/);
  diagnosticLine = line ? Number(line[1]) : undefined;
  byId("diagnostic-jump").hidden = !diagnosticLine || !atLine(diagnosticLine);
}

function reason(result) {
  if (result.failure === "timeout") return "执行超时";
  if (result.failure === "limit") return "输出超出限制";
  return result.code ? "退出码 " + result.code : "";
}

async function execute(action) {
  if (!active || running) return;
  resetResult();
  running = true;
  const revision = version;
  const controller = new AbortController();
  request = controller;
  const grading = action === "grade";
  const check = action === "check";
  const cases = grading ? active.challenge.cases : [];
  const inputs = grading ? cases.map(item => item.input) : [stdin.value];
  byId("run-status").textContent = check ? "正在编译检查…" : grading ? "正在运行用例…" : "正在编译并运行…";
  for (const id of ["run", "check", "grade"]) byId(id).disabled = true;
  try {
    const response = await fetch("/api/execute", {
      method: "POST",
      headers: {"Content-Type": "application/json"},
      body: JSON.stringify({action: check ? "check" : "run", source: editor.value, inputs, mode: active.mode}),
      signal: controller.signal
    });
    const reply = await response.json();
    if (revision !== version) return;
    if (!response.ok) throw new Error(reply.error);
    if (reply.stage === "compile") {
      const failure = reason(reply);
      byId("run-status").textContent = failure ? "编译未通过" : "编译通过";
      byId("stdout").textContent = failure || "当前代码已通过 Go 编译检查。";
      diagnostic("编译诊断", reply.stderr);
    } else if (grading) {
      let passed = 0;
      const messages = reply.results.map((result, index) => {
        const expected = cases[index];
        const failure = reason(result);
        if (!failure && !result.stderr && result.stdout === expected.output) {
          passed += 1;
          return "通过 · " + expected.name;
        }
        return "未通过 · " + expected.name + "\n预期\n" + expected.output + "实际\n" +
          (result.stdout || "（无输出）\n") + [failure, result.stderr].filter(Boolean).join("\n");
      });
      byId("run-status").textContent = passed + " / " + cases.length + " 通过";
      byId("stdout").textContent = messages.join("\n\n");
    } else {
      const result = reply.results[0];
      const failure = reason(result);
      byId("run-status").textContent = failure || "运行完成";
      byId("stdout").textContent = result.stdout || "（无标准输出）";
      diagnostic(active.mode === "test" ? "测试诊断" : "运行诊断",
        result.stderr || (failure && active.mode === "test" ? result.stdout : ""));
    }
  } catch (error) {
    if (revision !== version) return;
    byId("run-status").textContent = "请求未完成";
    diagnostic("运行器", error.message);
  } finally {
    if (revision === version) {
      request = undefined;
      running = false;
      for (const id of ["run", "check", "grade"]) byId(id).disabled = false;
    }
  }
}

editor.addEventListener("input", () => saveDraft());
editor.addEventListener("scroll", syncScroll);
editor.addEventListener("keydown", event => {
  if (event.key === "Enter" && (event.ctrlKey || event.metaKey)) {
    event.preventDefault();
    execute("run");
  }
});
stdin.addEventListener("input", () => saveDraft(false));
byId("run").onclick = () => execute("run");
byId("check").onclick = () => execute("check");
byId("grade").onclick = () => {
  byId("run").focus();
  execute("grade");
};
byId("auto").onchange = () => {
  state.auto = byId("auto").checked;
  if (!state.auto) clearTimeout(timer);
  save();
};
byId("search").oninput = () => { if (course) buildCatalog(); };
byId("mobile-nav").onclick = event => toggleSidebar(event.currentTarget.getAttribute("aria-expanded") !== "true");
byId("locate-experiment").onclick = () => experiment(false);
byId("apply-experiment").onclick = () => experiment(true);
byId("jump").onclick = () => byId("run").focus();
byId("back").onclick = () => byId("lesson-title").focus();
document.querySelector(".skip-link").onclick = event => {
  event.preventDefault();
  byId("lesson-title").focus();
};
byId("load-starter").onclick = () => {
  editor.value = active.challenge.starter;
  stdin.value = active.input;
  saveDraft(false);
  editor.focus();
};
byId("reset").onclick = () => {
  editor.value = active.source;
  stdin.value = active.input;
  saveDraft(false);
};
byId("export").onclick = () => {
  const url = URL.createObjectURL(new Blob([editor.value], {type: "text/plain;charset=utf-8"}));
  const link = html("a");
  link.href = url;
  link.download = byId("filename").textContent;
  link.click();
  setTimeout(() => URL.revokeObjectURL(url), 1000);
};
byId("diagnostic-jump").onclick = () => {
  const where = atLine(diagnosticLine);
  if (where) locate(where, "诊断位置");
};
byId("previous").onclick = () => {
  const prior = order[order.indexOf(activeID) - 1];
  if (prior) location.hash = prior;
};
byId("next").onclick = () => {
  state.completed[activeID] = true;
  save();
  updateProgress();
  const next = order[order.indexOf(activeID) + 1];
  if (next) location.hash = next;
};
function navigate(moveFocus = true) {
  const id = location.hash.slice(1);
  showLesson(Object.hasOwn(course.lessons, id) ? id : order[0], moveFocus);
}

fetch("/api/course").then(response => {
  if (!response.ok) throw new Error("HTTP " + response.status);
  return response.json();
}).then(data => {
  course = data;
  order = data.themes.flatMap(theme => theme.categories.flatMap(category => category.lessons));
  byId("version").textContent = data.version;
  window.addEventListener("hashchange", () => navigate());
  navigate(false);
}).catch(error => {
  byId("intro").textContent = "无法读取课程 · " + error.message;
});
