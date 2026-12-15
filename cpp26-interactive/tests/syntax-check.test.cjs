const { test } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const context = { AbortController, setTimeout, clearTimeout };
const file = path.join(__dirname, '../syntax-check.js');
if (fs.existsSync(file)) vm.runInNewContext(fs.readFileSync(file, 'utf8'), context);
function fixture() {
  assert.equal(typeof context.CppSyntax?.create, 'function');
  let source = 'first', compiler = 'g161';
  const states = [], calls = [], timers = new Map(); let next = 0;
  const checker = context.CppSyntax.create({
    getSnapshot: () => ({ lessonId: 'ch01-01', source, compiler, flags: '' }),
    check: (snapshot, signal) => new Promise((resolve, reject) => calls.push({ snapshot, signal, resolve, reject })),
    onState: state => states.push(state),
    setTimer: (callback, delay) => { const id = ++next; timers.set(id, { callback, delay }); return id; },
    clearTimer: id => timers.delete(id),
  });
  return { checker, calls, states, timers, setSource(value) { source = value; }, setCompiler(value) { compiler = value; }, fire(delay) { for (const [id, timer] of [...timers]) if (timer.delay === delay) { timers.delete(id); timer.callback(); } } };
}
const passed = { status: 'passed', markers: [], diagnostics: '' };
test('初始化或开启开关时不提交恢复的代码，首次编辑才排队', () => {
  const f = fixture();
  f.checker.setAutomatic(true);
  f.fire(1200);
  assert.equal(f.calls.length,0);
  f.setSource('user edited');
  f.checker.changed();
  f.fire(1200);
  assert.equal(f.calls[0].snapshot.source,'user edited');
});
test('关闭自动检查后不自动提交代码，手动检查可返回结果', async () => {
  const f = fixture(); f.checker.setAutomatic(false); f.checker.changed(); assert.equal(f.calls.length, 0);
  const promise = f.checker.checkNow(); assert.equal(f.calls.length, 1); assert.equal(f.states.at(-1).status, 'checking');
  f.calls[0].resolve(passed); await promise; assert.equal(f.states.at(-1).status, 'result'); assert.equal(f.states.at(-1).result.status, 'passed');
});
test('默认自动检查，停止输入后提交当前代码', async () => {
  const f = fixture(); f.checker.changed(); assert.equal(f.states.at(-1).status, 'waiting');
  f.fire(1200); assert.equal(f.calls.length, 1); assert.equal(f.calls[0].snapshot.source, 'first');
  f.calls[0].resolve(passed); await new Promise(resolve => setImmediate(resolve));
  assert.equal(f.states.at(-1).result.status, 'passed');
});
test('新用户和旧默认关闭记录改为开启，新版本的手动关闭继续保留', () => {
  assert.equal(typeof context.CppSyntax.initialAutomatic, 'function');
  for (const saved of [{}, { autoSyntax:false }, { autoSyntax:true }]) assert.equal(context.CppSyntax.initialAutomatic(saved), true);
  assert.equal(context.CppSyntax.initialAutomatic({ autoSyntaxPreferenceVersion:1, autoSyntax:false }), false);
  assert.equal(context.CppSyntax.initialAutomatic({ autoSyntaxPreferenceVersion:1, autoSyntax:true }), true);
});
test('自动检查合并连续编辑，仅检查暂停后的最新代码', async () => {
  const f = fixture(); f.checker.setAutomatic(true); f.setSource('second'); f.checker.changed(); f.setSource('latest'); f.checker.changed();
  assert.equal(f.calls.length, 0); f.fire(1200); assert.equal(f.calls.length, 1); assert.equal(f.calls[0].snapshot.source, 'latest');
  f.calls[0].resolve(passed); await new Promise(resolve => setImmediate(resolve)); assert.equal(f.states.at(-1).result.status, 'passed');
});
test('编辑或换编译器后旧响应被丢弃，即使服务没有响应取消', async () => {
  const f = fixture(); const old = f.checker.checkNow(); f.setSource('new source'); f.checker.changed(); assert.equal(f.calls[0].signal.aborted, true);
  f.calls[0].resolve({ status: 'failed', markers: [{ line: 1 }] }); await old; assert.notEqual(f.states.at(-1).status, 'result');
  const current = f.checker.checkNow(); f.setCompiler('clang_trunk'); f.checker.changed(); f.calls[1].resolve(passed); await current; assert.notEqual(f.states.at(-1).status, 'result');
});
test('取消和超时不能显示为检查通过，关闭自动检查清理等待请求', async () => {
  const f = fixture(); const request = f.checker.checkNow(); f.fire(30000); assert.equal(f.calls[0].signal.aborted, true); assert.equal(f.states.at(-1).status, 'error');
  f.calls[0].resolve(passed); await request; assert.equal(f.states.at(-1).status, 'error');
  f.checker.setAutomatic(true); f.checker.setAutomatic(false); f.fire(1200); assert.equal(f.calls.length, 1); assert.equal(f.timers.size, 0);
});
test('连接失败有明确错误状态，不留下成功状态', async () => {
  const f = fixture(); const request = f.checker.checkNow(); f.calls[0].reject(new Error('HTTP 503')); await request;
  assert.equal(f.states.at(-1).status, 'error'); assert.match(f.states.at(-1).message, /503/);
});
