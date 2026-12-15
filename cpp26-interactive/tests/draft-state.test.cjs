const { test } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const context = {};
const file = path.join(__dirname, '../draft-state.js');
if (fs.existsSync(file)) vm.runInNewContext(fs.readFileSync(file, 'utf8'), context);
const lesson = { id:'sample', code:'// 当前注释\nint main() {}', stdin:'21\n', draftBaseline:{ code:'int main() {}' } };
function api() { assert.equal(typeof context.CppDrafts?.migrate, 'function'); return context.CppDrafts; }
test('未编辑旧原例不再覆盖带注释的新原例', () => {
  const drafts = api().migrate({ sample:{ code:lesson.draftBaseline.code, stdin:lesson.stdin } }, [lesson]);
  assert.equal(drafts.sample, undefined);
});
test('升级原例保留用户自定义标准输入', () => {
  const drafts = api().migrate({ sample:{ code:lesson.draftBaseline.code, stdin:'42\n' } }, [lesson]);
  assert.equal(drafts.sample.code, lesson.code); assert.equal(drafts.sample.stdin, '42\n');
});
test('真正修改过的代码、注释或格式都原样保留', () => {
  for (const code of ['int main(){return 7;}', '// 我自己的笔记\nint main() {}', 'int main()\n{}']) {
    const drafts = api().migrate({ sample:{ code, stdin:'custom' } }, [lesson]);
    assert.equal(drafts.sample.code, code); assert.equal(drafts.sample.stdin, 'custom');
  }
});
test('未编辑当前原例不建立草稿，编辑后保存，恢复后移除', () => {
  const drafts = {}; const helper = api();
  helper.save(drafts, lesson, lesson.code, lesson.stdin); assert.equal(drafts.sample, undefined);
  helper.save(drafts, lesson, 'changed', lesson.stdin); assert.equal(drafts.sample.code, 'changed');
  helper.save(drafts, lesson, lesson.code, lesson.stdin); assert.equal(drafts.sample, undefined);
});
test('格式化升级识别旧原例，保留自定义输入与真正编辑过的代码', () => {
  const formatted = { ...lesson, code:'// 当前注释\nint main() {\n}\n', formatBaseline:{ code:lesson.code } };
  const migrated = api().migrate({ sample:{ code:lesson.code, stdin:'custom input' } }, [formatted]);
  assert.equal(migrated.sample.code, formatted.code);
  assert.equal(migrated.sample.stdin, 'custom input');
  const custom = '// 我的笔记\nint main(){ return 8; }';
  assert.equal(api().migrate({ sample:{ code:custom, stdin:'custom input' } }, [formatted]).sample.code, custom);
});
test('旧稿档案加载超时可结束等待，原代码保持可恢复', async () => {
  let expire;const isolated={setTimeout:fn=>{expire=fn;return 1;},clearTimeout:()=>{},document:{createElement:()=>({remove(){}}),head:{append(){}}}};
  vm.runInNewContext(fs.readFileSync(file,'utf8'),isolated);
  const promise=isolated.CppDrafts.ensureBaselines();assert.equal(typeof expire,'function');
  const rejected=assert.rejects(promise,/加载|超时/);expire();await rejected;
});
test('旧稿加载超时后的新尝试使用新URL，不复用挂起请求', async () => {
  let expire;const scripts=[];const isolated={setTimeout:fn=>{expire=fn;return 1;},clearTimeout:()=>{},document:{currentScript:{src:'http://localhost/draft-state.js?v=abc123'},createElement:()=>({remove(){}}),head:{append(script){scripts.push(script);}}}};
  vm.runInNewContext(fs.readFileSync(file,'utf8'),isolated);
  const first=isolated.CppDrafts.ensureBaselines(),reject=assert.rejects(first,/加载|超时/);expire();await reject;
  const second=isolated.CppDrafts.ensureBaselines();
  assert.equal(scripts[0].src,'./draft-baselines.js?attempt=1&v=abc123');
  assert.equal(scripts[1].src,'./draft-baselines.js?attempt=2&v=abc123');
  scripts[1].onload();await second;
});
