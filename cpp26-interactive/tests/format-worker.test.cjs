const { test } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const { pathToFileURL } = require('node:url');
const { Worker } = require('node:worker_threads');

const root = path.join(__dirname, '..');
const workerEntry = `
  const { parentPort, workerData } = require('node:worker_threads');
  const { readFile } = require('node:fs/promises');
  const { fileURLToPath } = require('node:url');
  globalThis.self = { postMessage: message => parentPort.postMessage(message) };
  globalThis.fetch = async input => {
    const url = new URL(input);
    if (workerData.failStyle && url.pathname.endsWith('/.clang-format')) {
      return new Response(null, { status:503 });
    }
    const contentType = url.pathname.endsWith('.wasm') ? 'application/wasm' : 'text/plain';
    return new Response(await readFile(fileURLToPath(url)), { headers:{ 'Content-Type':contentType } });
  };
  import(workerData.url).then(() => {
    parentPort.on('message', data => self.onmessage({ data }));
  });
`;

test('首次规则请求失败后，同一编辑器的下次格式化能加载真实 clang-format', { timeout:5000 }, async t => {
  const workers = [];
  t.after(() => Promise.all(workers.map(worker => worker.terminate())));
  class BrowserWorker {
    constructor(url) {
      this.thread = new Worker(workerEntry, { eval:true, workerData:{ url:url.href, failStyle:workers.length === 0 } });
      workers.push(this.thread);
      this.thread.on('message', data => this.onmessage({ data }));
      this.thread.on('error', error => this.onerror(error));
    }
    postMessage(value) { this.thread.postMessage(value); }
    terminate() { this.thread.terminate(); }
  }

  const context = {
    URL, setTimeout, clearTimeout, Worker:BrowserWorker,
    document:{
      baseURI:pathToFileURL(path.join(root, 'index.html')).href,
      addEventListener() {},
      getElementById:() => ({ addEventListener() {} })
    }
  };
  vm.runInNewContext(fs.readFileSync(path.join(root, 'editor.js'), 'utf8'), context);
  const source = 'int main(){return 0;}';
  await assert.rejects(context.CppEditor.format(source), /无法加载课程格式化规则/);
  const { result, version } = await context.CppEditor.format(source);
  assert.match(result, /int main\(\) \{\n    return 0;\n\}/);
  assert.match(version, /clang-format/i);
});
