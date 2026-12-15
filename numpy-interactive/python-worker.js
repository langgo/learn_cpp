let engine;
let handler;

async function loadRuntime() {
  const manifest = await fetch(new URL('./vendor/runtime.json', import.meta.url));
  if (!manifest.ok) throw new Error('无法读取运行时清单');
  const {pyodide} = await manifest.json();
  const indexURL = new URL('./vendor/pyodide/' + pyodide + '/', import.meta.url).href;
  const {loadPyodide} = await import(indexURL + 'pyodide.mjs');
  engine = await loadPyodide({indexURL});
  await engine.loadPackage('numpy');
  const support = await fetch(new URL('./runtime_support.py', self.location.href));
  if (!support.ok) throw new Error('运行器脚本无法加载');
  const scope = engine.toPy({});
  try {
    engine.runPython(await support.text(), {globals: scope});
    handler = scope.get('handle_request');
  } finally {
    scope.destroy();
  }
  return engine.runPython('import sys, numpy; f"Python {sys.version.split()[0]} · NumPy {numpy.__version__}"');
}

let ready;
self.onmessage = async ({data}) => {
  try {
    ready ??= loadRuntime();
    const version = await ready;
    if (data.action === 'start') {
      self.postMessage({id: data.id, version});
      return;
    }
    const result = JSON.parse(handler(data.action, data.code, data.input));
    self.postMessage({id: data.id, ...result});
  } catch (error) {
    self.postMessage({
      id: data.id,
      error: data.action === 'start'
        ? '无法启动本地 Python。请确认已准备依赖并通过 HTTP 打开页面。'
        : String(error.message || error),
    });
  }
};
