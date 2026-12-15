const { test } = require('node:test');
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');
const path = require('node:path');
const context = {};
const file = path.join(__dirname, '../source-focus.js');
if (fs.existsSync(file)) vm.runInNewContext(fs.readFileSync(file, 'utf8'), context);
function focus(source, fragments, options) {
  assert.equal(typeof context.CppSource?.focusLines, 'function');
  return Array.from(context.CppSource.focusLines(source, fragments, options));
}
test('中文说明中的代码片段不被误认为实际语句', () => {
  assert.deepEqual(focus('// counter++ 只修改当前对象\ncounter++;', ['counter++']), [2]);
  assert.deepEqual(focus('// counter++ 已删除\nint other{};', ['counter++']), []);
});
test('匹配可以跨空白和注释，并保留原来的代码行号', () => {
  assert.deepEqual(focus('std::\n// 中间说明\ncout << 42;', ['std::cout']), [1, 2, 3]);
});
test('保留字符串和原始字符串中的斜杠，不误删后续语句', () => {
  assert.deepEqual(focus('const char* url="https://example.com";\n/* counter++ */\ncounter++;', ['counter++']), [3]);
  assert.deepEqual(focus('auto text=R"tag(// /*)tag";\nint value=1\'000;\n// counter++\ncounter++;', ['counter++']), [4]);
});
test('仅显式选择的注释示例允许定位注释', () => {
  assert.deepEqual(focus('// int missing;\nint safe{};', ['int missing']), []);
  assert.deepEqual(focus('// int missing;\nint safe{};', ['int missing'], { includeComments:true }), [1]);
});
test('带编码前缀的字符字面量不会让后续注释成为代码', () => {
  assert.deepEqual(focus("auto letter = u8'a';\n// counter++ 说明\ncounter++;", ['counter++']), [3]);
  assert.deepEqual(focus("auto value = 0x1'ff;\n// counter++\ncounter++;", ['counter++']), [3]);
});
test('字符串含emoji时，位置映射仍使用相同UTF16索引', () => {
  assert.deepEqual(focus('const char* text="😀";\nint value;', ['int value;']), [2]);
  assert.deepEqual(focus('const char* text="😀😀😀";\nint value;\nint other;', ['int value;']), [2]);
});
test('代码定位只匹配完整 token，不匹配字符串里的语句或 token 的子串', () => {
  const source = [
    'std::cout << "int count = 3;";',
    'auto text = u8R"(int count = 3;)";',
    'int count = 3;',
    'int recount = 3;',
    'intcount = 3;',
    'int count = 30;',
    'if (left != right) {}',
    'left = right;',
  ].join('\n');
  assert.deepEqual(focus(source, ['int count = 3;']), [3]);
  assert.deepEqual(focus(source, ['count']), [3, 6]);
  assert.deepEqual(focus(source, ['= right']), [8]);
});
test('保留显式字符串、字符和原始字符串边界的定位', () => {
  const source = [
    'std::cout << "a b";',
    'std::cout << "ab";',
    'auto letter = u8\'a\';',
    'auto text = R"tag(first line',
    'last line)tag";',
    'auto fake = R"(std::cout << "a b")";',
  ].join('\n');
  assert.deepEqual(focus(source, ['std::cout << "a b']), [1]);
  assert.deepEqual(focus(source, ['"ab"']), [2]);
  assert.deepEqual(focus(source, ["u8'a'"]), [3]);
  assert.deepEqual(focus(source, ['R"tag(first line']), [4]);
  assert.deepEqual(focus(source, ['last line)tag"']), [5]);
});
