const assert = require('node:assert/strict');
const { createHash } = require('node:crypto');

const defaultCompiler = 'g162';
const compileOptions = (standard, flags) => `-std=c++${standard} -Wall -Wextra -pedantic -pthread ${flags ?? ''}`.trim();
const sha256 = source => createHash('sha256').update(source).digest('hex');
const caseKey = (id, label) => JSON.stringify([id, label]);

function indexRows(rows, key, report) {
  assert.ok(Array.isArray(rows), `${report}: 缺少回执或尝试数组`);
  const result = new Map();
  for (const row of rows) {
    assert.ok(row && typeof row.id === 'string' && row.id, `${report}: 无效回执 ID`);
    const id = key(row);
    assert.ok(!result.has(id), `${report}: 重复回执 ${id}`);
    result.set(id, row);
  }
  return result;
}

function expectedPath(row, lesson, variant, minimum, name) {
  assert.equal(typeof row.output, 'string', `${name}: 缺少实际输出`);
  const primary = variant ? [variant.output] : [lesson.expected];
  const fallback = variant ? [] : [...(lesson.fallbackOutputs ?? [])];
  if (minimum) {
    primary.push(...(lesson.minimumExpectedOutputs ?? []));
    fallback.push(...(lesson.minimumFallbackOutputs ?? []));
  }
  const output = row.output.trimEnd();
  if (primary.some(text => text.trimEnd() === output)) return 'program';
  assert.ok(fallback.some(text => text.trimEnd() === output), `${name}: 实际输出不符合正常或接口检测分支`);
  return 'feature-detection';
}

function verifyReceipt(row, lesson, variant, minimum, name) {
  assert.ok(row, `${name}: 缺少成功执行回执`);
  assert.equal(row.id, lesson.id, `${name}: 回执对应的知识点不一致`);
  assert.equal(row.sourceSha256, sha256(lesson.code), `${name}: 源码已变，需重新验证`);
  assert.equal(row.input, variant ? variant.stdin : lesson.stdin ?? '', `${name}: 输入不一致`);
  const compiler = lesson.compiler || defaultCompiler;
  if (!minimum || !/^local:\S/.test(row.compiler ?? '')) assert.equal(row.compiler, compiler, `${name}: 编译器不一致`);
  const standard = minimum ? lesson.standard : 26;
  if (minimum) assert.equal(row.standard, standard, `${name}: 最低标准不一致`);
  assert.equal(typeof row.options === 'string' ? row.options.trim() : undefined, compileOptions(standard, lesson.flags), `${name}: 编译选项不一致`);
  assert.equal(row.compileExitCode, 0, `${name}: 构建失败`);
  assert.equal(row.didExecute, true, `${name}: 程序未执行`);
  assert.equal(row.exitCode, 0, `${name}: 程序未正常退出`);
  assert.ok(Number.isFinite(Date.parse(row.verifiedAt)), `${name}: 缺少有效执行时间`);
  assert.ok(row.diagnostics === null || (typeof row.diagnostics === 'string' && !row.diagnostics.trim()), `${name}: 编译存在诊断或证据字段未记录`);
  assert.ok(row.stderr === null || typeof row.stderr === 'string', `${name}: 运行期诊断无效`);
  const path = expectedPath(row, lesson, variant, minimum, name);
  assert.equal(row.executionPath, path, `${name}: 执行路径标注有误`);
  assert.equal(row.standardFeatureNotExecuted, path === 'feature-detection', `${name}: 接口检测标注有误`);
}

function validateReceipts(report, lessons, kind) {
  const minimum = kind === 'minimum';
  const practice = kind === 'practice';
  const activeLessons = minimum ? lessons.filter(lesson => lesson.standard !== 26) : lessons;
  const active = practice
    ? activeLessons.flatMap(lesson => (lesson.challenge?.cases ?? []).map(variant => ({ lesson, variant })))
    : activeLessons.map(lesson => ({ lesson }));
  const key = practice ? row => caseKey(row.id, row.label) : row => row.id;
  const entries = indexRows(report[minimum ? 'records' : 'entries'], key, kind);
  const attempts = indexRows(report.attempts, key, kind);
  for (const { lesson, variant } of active) {
    const id = variant ? caseKey(lesson.id, variant.label) : lesson.id;
    const name = `${kind} ${variant ? `${lesson.id} / ${variant.label}` : lesson.id}`;
    const entry = entries.get(id);
    const row = practice ? entry?.entry : entry;
    const attempt = attempts.get(id);
    assert.ok(attempt, `${name}: 缺少当前执行尝试`);
    assert.ok(['passed', 'feature-detection'].includes(attempt.status), `${name}: 最近验证未通过（${attempt.status}）`);
    verifyReceipt(row, lesson, variant, minimum, name);
    assert.equal(attempt.status, row.executionPath === 'feature-detection' ? 'feature-detection' : 'passed', `${name}: 最近尝试与执行路径不一致`);
    assert.ok(Number.isFinite(Date.parse(attempt.attemptedAt)), `${name}: 缺少执行尝试时间`);
    for (const field of ['compiler', 'options', 'sourceSha256', 'input', 'compileExitCode', 'didExecute', 'exitCode', 'output', 'diagnostics', 'stderr', 'verifiedAt']) {
      assert.equal(attempt[field], row[field], `${name}: 最近尝试与最后成功回执的 ${field} 不一致`);
    }
    if (minimum) assert.equal(attempt.standard, lesson.standard, `${name}: 最近尝试的最低标准不一致`);
    entries.delete(id);
    attempts.delete(id);
  }
  assert.equal(entries.size, 0, `${kind}: 存在非现行回执 ${[...entries.keys()].join(', ')}`);
  assert.equal(attempts.size, 0, `${kind}: 存在非现行尝试 ${[...attempts.keys()].join(', ')}`);
}

module.exports = { validateReceipts };
