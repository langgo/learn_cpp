const { test } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const { spawnSync } = require('node:child_process');
const base = path.join(__dirname, '..');
const context = {};
vm.runInNewContext(fs.readFileSync(path.join(base, 'curriculum.js'), 'utf8'), context);
const lessons = new Map(context.CppCourse.chapters.flatMap(c => c.lessons).map(l => [l.id, l]));
const build = path.join(base, '.agents/unit-tests/build');
fs.mkdirSync(build, { recursive: true });
function compile(id, extra = '', code = lessons.get(id).code) {
  const source = path.join(build, id + '.cpp'), binary = path.join(build, id);
  fs.writeFileSync(source, code + extra);
  const result = spawnSync(process.env.CXX || 'c++', ['-std=c++20', '-Wall', '-Wextra', '-pedantic', source, '-o', binary], { encoding: 'utf8', timeout: 100000 });
  assert.equal(result.status, 0, result.stderr);
  assert.equal(result.stderr, '');
  return binary;
}
test('整数倍增拒绝解析成功但超出练习范围的输入', () => {
  const binary = compile('ch01-05');
  for (const [input, expected] of [['0', '0'], ['-1000', '-2000'], ['1001', 'input out of range'], ['2147483647', 'input out of range'], ['hello', 'invalid input']]) {
    const result = spawnSync(binary, { input, encoding: 'utf8', timeout: 10000 });
    assert.equal(result.status, 0, input + ': ' + (result.error?.message || result.stderr)); assert.equal(result.stdout.trim(), expected, input);
  }
});
test('运行期 constexpr 平方在乘法前拒绝超范围值', () => {
  const binary = compile('ch11-04');
  for (const [input, expected] of [['7', '49'], ['100', '10000'], ['101', 'input out of range'], ['46341', 'input out of range'], ['hello', 'invalid input']]) {
    const result = spawnSync(binary, { input, encoding: 'utf8', timeout: 10000 });
    assert.equal(result.status, 0, input + ': ' + (result.error?.message || result.stderr)); assert.equal(result.stdout.trim(), expected, input);
  }
});
test('协程帧所有者不允许复制构造或复制赋值', () => {
  const traits = '\n#include <type_traits>\nstatic_assert(!std::is_copy_constructible_v<Task>);\nstatic_assert(!std::is_copy_assignable_v<Task>);\n';
  for (const id of ['coro-owner', 'coro-pause', 'coro-01', 'coro-value']) compile(id, traits);
});
test('分配数量在转换与乘法前拒绝负值、超预算值和解析失败', () => {
  const binary = compile('resource-13');
  for (const [input, expected] of [['0', '0 0'], ['4', '4 0'], ['-1', 'invalid count'], ['1001', 'count out of range'], ['9223372036854775807', 'count out of range'], ['hello', 'invalid count']]) {
    const result = spawnSync(binary, { input, encoding:'utf8', timeout:10000 });
    assert.equal(result.status, 0, input + ': ' + result.stderr);
    assert.equal(result.stdout.trim(), expected, input);
  }
});
test('求和练习接受闭区间边界，在循环前拒绝超界', () => {
  for (const [id, name] of [['tool-02', 'total'], ['tool-04', 'sum_to']]) {
    const code = lessons.get(id).code.split('\nint main()')[0];
    const checks = `\nint main() {
      if (${name}(0) != 0 || ${name}(1) != 1 || ${name}(100) != 5050) return 1;
      for (int upper : {-1, 101, 2147483647}) {
        try { ${name}(upper); return 2; } catch (const std::out_of_range&) {}
      }
    }\n`;
    const binary = compile(id, checks, code);
    const result = spawnSync(binary, { encoding:'utf8', timeout:10000 });
    assert.equal(result.status, 0, id + ': ' + result.stderr);
  }
});
