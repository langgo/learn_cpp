const { test } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');
const context = { globalThis: {}, AbortController, setTimeout, clearTimeout };
vm.runInNewContext(fs.readFileSync(require('node:path').join(__dirname, '../runner.js'), 'utf8'), context);
const runner = context.globalThis.CppRunner;

test('提交当前源码、输入与 C++26 选项，不请求长期保存源码', () => {
  const request = runner.makeRequest('int main() {}', '42\n', '-freflection');
  assert.equal(request.source, 'int main() {}');
  assert.equal(request.options.executeParameters.stdin, '42\n');
  assert.match(request.options.userArguments, /-std=c\+\+26/);
  assert.match(request.options.userArguments, /-freflection/);
  assert.equal(request.options.compilerOptions.executorRequest, true);
  assert.equal(request.allowStoreCodeDebug, false);
});

test('执行结果来自服务的 stdout，非教学参考输出', () => {
  const r = runner.parseResult({ code: 0, didExecute: true, stdout: [{ text: '42' }], stderr: [], buildResult: { code: 0, stderr: [] } });
  assert.equal(r.status, 'success');
  assert.equal(r.output, '42');
  assert.equal(r.exitCode, 0);
});

test('编译失败不冒充执行成功，保留错误行', () => {
  const r = runner.parseResult({ code: 1, didExecute: false, buildResult: { code: 1, stderr: [{ text: 'error: unknown name', tag: { line: 4 } }] } });
  assert.equal(r.status, 'compile-error');
  assert.match(r.diagnostics, /unknown name/);
  assert.equal(r.lines[0], 4);
});

test('运行非零退出与无法执行分别呈现', () => {
  assert.equal(runner.parseResult({ code: 2, didExecute: true, buildResult: { code: 0 } }).status, 'runtime-error');
  assert.equal(runner.parseResult({ code: 0, didExecute: false, buildResult: { code: 0 } }).status, 'not-executed');
});

test('清除 ANSI 颜色控制符，支持编译加执行的嵌套结果', () => {
  const r = runner.parseResult({ code: 0, execResult: { code: 0, didExecute: true, stdout: [{ text: '\u001b[31mhello\u001b[0m' }] } });
  assert.equal(r.status, 'success');
  assert.equal(r.output, 'hello');
});

test('语法检查只编译，不运行，并使用同一节 C++26 特性选项', () => {
  assert.equal(typeof runner.makeCheckRequest, 'function');
  const request = runner.makeCheckRequest('int main() {}', '-freflection');
  assert.equal(request.source, 'int main() {}');
  assert.match(request.options.userArguments, /-fsyntax-only/);
  assert.match(request.options.userArguments, /-freflection/);
  assert.equal(request.options.compilerOptions.executorRequest, false);
  assert.equal(request.options.compilerOptions.skipAsm, true);
  assert.equal(request.options.filters.execute, false);
});

test('语法诊断保留具体行列、消息和错误警告级别，库文件错误不错误标在用户代码上', () => {
  assert.equal(typeof runner.parseCheckResult, 'function');
  const result = runner.parseCheckResult({ code: 1, stderr: [
    { text: '\u001b[31merror: unknown name\u001b[0m', tag: { file: 'example.cpp', line: 4, column: 9, text: 'error: unknown name', severity: 3 } },
    { text: 'warning: unused', tag: { file: 'example.cpp', line: 2, column: 5, text: 'warning: unused', severity: 2 } },
    { text: 'error: library failure', tag: { file: '/usr/include/header.hpp', line: 300, column: 1, text: 'error: library failure', severity: 3 } },
  ] });
  assert.equal(result.status, 'failed');
  assert.equal(result.markers.length, 2);
  assert.equal(result.markers[0].line, 4);
  assert.equal(result.markers[0].column, 9);
  assert.equal(result.markers[0].severity, 'error');
  assert.equal(result.markers[1].severity, 'warning');
  assert.match(result.diagnostics, /library failure/);
  assert.doesNotMatch(result.diagnostics, /\u001b/);
});

test('通过编译检查与超时未完成检查明确区分', () => {
  assert.equal(typeof runner.parseCheckResult, 'function');
  assert.equal(runner.parseCheckResult({ code: 0, stderr: [] }).status, 'passed');
  assert.equal(runner.parseCheckResult({ code: -1, timedOut: true, stderr: [] }).status, 'incomplete');
});
