(() => {
  'use strict';
  const $ = id => document.getElementById(id), backing = $('editor');
  const models = new Map();
  const viewStates = new Map();
  const modelLimit = 8;
  let editor, monacoApi, synchronizing = false, decorationIds = [], worker, formatId = 0, activeLesson = '', wrapped = false;
  let handlingContentChange = false, highlightRevision = 0;
  const pending = new Map();
  const assetVersions = globalThis.CppAssetVersions ?? {};
  function status(text) { $('editor-status').textContent = text; }
  function discardWorker(instance, error) {
    if (instance !== worker) return;
    worker = null;
    instance.terminate();
    for (const entry of pending.values()) {
      clearTimeout(entry.timer);
      entry.reject(error);
    }
    pending.clear();
  }
  function format(source) {
    if (!worker) {
      const url = new URL('./format-worker.js', document.baseURI);
      if (assetVersions.formatter) url.searchParams.set('v', assetVersions.formatter);
      const instance = new Worker(url, { type:'module' });
      worker = instance;
      instance.onmessage = ({ data }) => {
        if (instance !== worker) return;
        if (data.initializationFailed) {
          // 动态模块加载失败也可能被缓存，下一次格式化使用新的工作线程。
          discardWorker(instance, new Error(data.error));
          return;
        }
        const entry = pending.get(data.id);
        if (!entry) return;
        clearTimeout(entry.timer);
        pending.delete(data.id);
        if (data.error) entry.reject(new Error(data.error));
        else entry.resolve(data);
      };
      instance.onerror = () => discardWorker(instance, new Error('无法加载格式化工具。请通过本地 HTTP 服务打开网页。'));
    }
    const instance = worker;
    const id = ++formatId;
    return new Promise((resolve, reject) => {
      const timer = setTimeout(() => discardWorker(instance, new Error('格式化等待超时，请重试。')), 20000);
      pending.set(id, { resolve, reject, timer });
      try {
        instance.postMessage({ id, source });
      } catch (error) {
        discardWorker(instance, error);
      }
    });
  }
  function selectLesson(id) {
    highlightRevision++;
    if (editor && activeLesson) viewStates.set(activeLesson, editor.saveViewState());
    activeLesson = id;
    if (!editor) return;
    synchronizing = true;
    try {
      let model = models.get(id);
      if (!model) model = monacoApi.editor.createModel(backing.value, 'cpp', monacoApi.Uri.parse(`inmemory://course/${id}.cpp`));
      else if (model.getValue() !== backing.value) model.setValue(backing.value);
      // 最近访问的课节保留撤销栈；较早的模型释放，代码草稿由学习记录恢复。
      models.delete(id); models.set(id, model);
      decorationIds = editor.deltaDecorations(decorationIds, []);
      editor.setModel(model);
      if (viewStates.has(id)) editor.restoreViewState(viewStates.get(id));
      while (models.size > modelLimit) {
        const oldest = models.keys().next().value;
        models.get(oldest).dispose();
        models.delete(oldest); viewStates.delete(oldest);
      }
    } finally { synchronizing = false; }
    const model = editor.getModel();
    monacoApi.editor.setModelMarkers(model, 'compiler', []);
  }
  function syncValue() {
    if (!editor || editor.getValue() === backing.value) return;
    synchronizing = true; editor.getModel().setValue(backing.value); synchronizing = false;
  }
  function replaceCode(code) {
    backing.value = code;
    if (!editor || editor.getValue() === code) return;
    synchronizing = true;
    try {
      editor.pushUndoStop();
      editor.executeEdits('course', [{ range:editor.getModel().getFullModelRange(), text:code }]);
      editor.pushUndoStop();
    } finally { synchronizing = false; }
  }
  function updateHighlights(lines, scroll) {
    if (!editor) return;
    const revision = ++highlightRevision;
    if (handlingContentChange) {
      // Monaco 可能还在更新当前编辑操作的装饰，等通知结束再刷新高亮。
      queueMicrotask(() => {
        if (revision === highlightRevision) applyHighlights(lines, scroll);
      });
      return;
    }
    applyHighlights(lines, scroll);
  }
  function applyHighlights(lines, scroll) {
    syncValue();
    decorationIds = editor.deltaDecorations(decorationIds, lines.map(line => ({ range:new monacoApi.Range(line, 1, line, 1), options:{ isWholeLine:true, className:'lesson-code-highlight', linesDecorationsClassName:'lesson-line-marker', overviewRuler:{ color:'#d9956b', position:monacoApi.editor.OverviewRulerLane.Left } } })));
    if (scroll && lines.length) editor.revealLineInCenterIfOutsideViewport(Math.min(...lines), monacoApi.editor.ScrollType.Immediate);
  }
  function setDiagnostics(result, owner = 'compiler') {
    if (!editor) return;
    const model = editor.getModel();
    const items = result.markers ?? (result.lines ?? []).map(line => ({ line, column:1, severity:result.status === 'compile-error' ? 'error' : 'warning', message:result.diagnostics || '编译器诊断' }));
    const severity = { error:monacoApi.MarkerSeverity.Error, warning:monacoApi.MarkerSeverity.Warning, info:monacoApi.MarkerSeverity.Info };
    const markers = items.filter(item => item.line <= model.getLineCount()).map(item => {
      const max = model.getLineMaxColumn(item.line), column = Math.min(item.column, max);
      return { startLineNumber:item.line, endLineNumber:item.line, startColumn:column, endColumn:Math.min(item.endColumn || column + 1, max), severity:severity[item.severity], message:item.message };
    });
    monacoApi.editor.setModelMarkers(model, owner, markers);
  }
  function clearDiagnostics() { if (!editor) return; for (const owner of ['compiler', 'syntax']) monacoApi.editor.setModelMarkers(editor.getModel(), owner, []); }
  function jump(line, column = 1) { if (!editor) return false; editor.revealLineInCenter(line); editor.setPosition({ lineNumber:line, column }); editor.focus(); return true; }
  async function formatCurrent() {
    const source = backing.value, id = activeLesson;
    $('format-code').disabled = true; status('正在使用 clang-format…');
    try {
      const data = await format(source);
      if (id !== activeLesson || source !== backing.value) { status('代码已变化，本次格式化未覆盖新内容'); return; }
      if (editor) { editor.pushUndoStop(); editor.executeEdits('clang-format', [{ range:editor.getModel().getFullModelRange(), text:data.result }]); editor.pushUndoStop(); editor.focus(); }
      else { backing.value = data.result; backing.dispatchEvent(new Event('input')); }
      status(`已格式化 · ${data.version}`);
    } catch (error) { status(error.message); }
    finally { $('format-code').disabled = false; }
  }
  function expanded(open) { document.querySelector('.code-panel').classList.toggle('expanded', open); $('expand-code').setAttribute('aria-pressed', String(open)); $('expand-code').textContent = open ? '收起' : '展开'; editor?.layout(); }
  globalThis.CppEditor = { selectLesson, syncValue, replaceCode, updateHighlights, setDiagnostics, clearDiagnostics, jump, format, get instance() { return editor; }, focus() { if (editor) editor.focus(); else backing.focus(); }, selectAll() { if (editor) { editor.setSelection(editor.getModel().getFullModelRange()); editor.focus(); } else { backing.focus(); backing.select(); } }, setTheme(dark) { monacoApi?.editor.setTheme(dark ? 'cpp-learning-dark' : 'cpp-learning-dark'); } };
  $('format-code').addEventListener('click', formatCurrent);
  $('undo-code').addEventListener('click', () => editor ? editor.trigger('toolbar', 'undo') : document.execCommand('undo'));
  $('redo-code').addEventListener('click', () => editor ? editor.trigger('toolbar', 'redo') : document.execCommand('redo'));
  $('find-code').addEventListener('click', () => editor ? editor.getAction('actions.find').run() : backing.focus());
  $('wrap-code').addEventListener('click', () => { wrapped = !wrapped; $('wrap-code').setAttribute('aria-pressed', String(wrapped)); editor?.updateOptions({ wordWrap:wrapped ? 'on' : 'off' }); });
  $('expand-code').addEventListener('click', () => expanded(!document.querySelector('.code-panel').classList.contains('expanded')));
  document.addEventListener('keydown', event => { if (event.key === 'Escape') expanded(false); if (event.altKey && event.shiftKey && event.code === 'KeyF') { event.preventDefault(); formatCurrent(); } });
  if (!globalThis.require) { status('基础编辑器 · 增强编辑器未加载'); return; }
  require.config({ paths:{ vs:'vendor/monaco' }, urlArgs:assetVersions.monaco ? 'v=' + assetVersions.monaco : '' });
  require(['vs/editor/editor.main'], () => {
    monacoApi = globalThis.monaco;
    monacoApi.editor.defineTheme('cpp-learning-dark', { base:'vs-dark', inherit:true, rules:[{ token:'comment', foreground:'86A49A' }, { token:'string', foreground:'DFBA87' }, { token:'keyword', foreground:'A6C7EF' }, { token:'number', foreground:'B0D5AC' }], colors:{ 'editor.background':'#16242D', 'editor.foreground':'#E3E9E9', 'editorLineNumber.foreground':'#708695', 'editorLineNumber.activeForeground':'#FFD0A9', 'editor.lineHighlightBackground':'#FFFFFF08', 'editorCursor.foreground':'#FFE4BE', 'editor.selectionBackground':'#405869', 'editorWidget.background':'#223440' } });
    $('monaco-editor').hidden = false; document.querySelector('.editor-wrap').hidden = true;
    editor = monacoApi.editor.create($('monaco-editor'), { value:backing.value, language:'cpp', theme:'cpp-learning-dark', fontSize:13, fontFamily:'SFMono-Regular, Consolas, Liberation Mono, monospace', lineHeight:24, tabSize:4, insertSpaces:true, automaticLayout:true, minimap:{ enabled:false }, padding:{ top:12, bottom:12 }, scrollBeyondLastLine:false, bracketPairColorization:{ enabled:true }, guides:{ bracketPairs:true, indentation:true }, matchBrackets:'always', folding:true, renderWhitespace:'selection', wordWrap:'off', quickSuggestions:true, suggest:{ showWords:true }, accessibilitySupport:'auto', ariaLabel:'C++ 代码编辑器', fixedOverflowWidgets:true });
    editor.getModel().dispose(); selectLesson(activeLesson);
    editor.onDidChangeModelContent(() => {
      if (synchronizing) return;
      handlingContentChange = true;
      try {
        backing.value = editor.getValue();
        backing.dispatchEvent(new Event('input'));
        clearDiagnostics();
      } finally {
        handlingContentChange = false;
      }
    });
    editor.onMouseDown(event => { if (event.target.type === monacoApi.editor.MouseTargetType.GUTTER_LINE_NUMBERS && event.target.position) document.dispatchEvent(new CustomEvent('cpp-code-line', { detail:event.target.position.lineNumber })); });
    monacoApi.languages.registerDocumentFormattingEditProvider('cpp', { async provideDocumentFormattingEdits(model) { const version = model.getVersionId(), source = model.getValue(), data = await format(source); return version === model.getVersionId() ? [{ range:model.getFullModelRange(), text:data.result }] : []; } });
    status('Monaco · C++'); document.dispatchEvent(new Event('cpp-editor-ready'));
  }, () => status('基础编辑器 · 增强编辑器加载失败'));
})();
