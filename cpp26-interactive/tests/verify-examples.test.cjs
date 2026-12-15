const assert = require('node:assert/strict');
const { spawnSync } = require('node:child_process');
const fs = require('node:fs');
const path = require('node:path');
const { test } = require('node:test');

const base = path.resolve(__dirname, '..');
const source = '#include <iostream>\nint main() { std::cout << 42; }\n';
const defaultLesson = { id: 'one', title: 'Current', code: source, expected: '42', stdin: '', standard: 98 };
const result = (output = '42', { build = {}, execution = {} } = {}) => ({
  buildResult: { code: 0, stderr: [], ...build },
  execResult: { didExecute: true, code: 0, stdout: [{ text: output }], stderr: [], ...execution },
});
const wrapper = `
import io, json, pathlib, runpy, sys, urllib.parse, urllib.request
root = pathlib.Path(sys.argv.pop(1))
responses = json.loads((root / 'responses.json').read_text())
def urlopen(request, timeout):
    payload = json.loads(request.data)['options']
    stdin = payload['executeParameters']['stdin']
    with (root / 'requests').open('a') as calls:
        calls.write(json.dumps([stdin, request.full_url, payload['userArguments']]) + '\\n')
    response = responses[stdin]
    if response == 'offline':
        raise OSError('simulated offline response')
    return io.StringIO(json.dumps(response))
urllib.request.urlopen = urlopen
sys.path.insert(0, str(root / 'scripts'))
runpy.run_path(str(root / 'scripts/verify-examples.py'), run_name='__main__')
`;

function fixture(t, lessons, responses) {
  const scratch = path.join(base, '.agents/unit-tests/build');
  fs.mkdirSync(scratch, { recursive: true });
  const root = fs.mkdtempSync(path.join(scratch, 'verify-'));
  t.after(() => fs.rmSync(root, { recursive: true, force: true }));
  const writeJson = (file, data) => fs.writeFileSync(path.join(root, file), JSON.stringify(data));
  const readJson = file => JSON.parse(fs.readFileSync(path.join(root, file), 'utf8'));
  fs.mkdirSync(path.join(root, 'scripts'));
  for (const script of ['verify-examples.py', 'execution_cache.py']) {
    fs.copyFileSync(path.join(base, 'scripts', script), path.join(root, 'scripts', script));
  }
  fs.writeFileSync(path.join(root, 'scripts/check-content.mjs'), '');
  fs.writeFileSync(path.join(root, 'curriculum.js'), `globalThis.CppCourse = ${JSON.stringify({chapters:[{lessons}]})};\n`);
  writeJson('responses.json', responses);
  return {
    root, readJson, writeJson,
    run: (...args) => spawnSync('python3', ['-B', '-c', wrapper, root, ...args], { encoding:'utf8', timeout:60000 }),
    calls: () => fs.readFileSync(path.join(root, 'requests'), 'utf8').trimEnd().split('\n').map(line => JSON.parse(line)),
  };
}

const cases = ['','second','third'].map((stdin,index) => ({ label: `case${index}`, stdin, output: '42' }));

test('验收拒绝截断和畸形响应，保存其他用例和逐项失败', t => {
  const lesson = {...defaultLesson, challenge:{cases}};
  const f = fixture(t, [lesson], { '':result('42',{build:{truncated:true}}), second:null, third:result() });
  const run = f.run('--cases','--fresh');
  assert.equal(run.status, 1, run.stderr);
  assert.doesNotMatch(run.stderr, /Traceback/);
  assert.deepEqual(f.calls().map(call => call[0]).sort(), ['','second','third']);
  assert.equal(f.readJson('validation/execution.json').attempts[0].status, 'truncated');
  const practice = f.readJson('validation/practice-execution.json');
  assert.deepEqual(practice.attempts.map(row => row.status), ['truncated','invalid-response','passed']);
  assert.equal(practice.entries[0].entry.output, '42');
});

test('最低标准用原标准和选项，区分合法输出与守卫分支', t => {
  const a = {...defaultLesson, flags:'-DCLASSROOM=1', minimumExpectedOutputs:['99']};
  const b = {...defaultLesson, id:'guarded', stdin:'guarded', standard:23, minimumFallbackOutputs:['no interface']};
  const f = fixture(t, [a,b], { '':result('99'), guarded:result('no interface') });
  const run = f.run('--minimum','--fresh');
  assert.equal(run.status, 0, run.stderr);
  const {records} = f.readJson('validation/minimum-standards.json');
  assert.deepEqual(records.map(row=>[row.standard,row.executionPath]), [[98,'program'],[23,'feature-detection']]);
  assert.match(records[0].options, /^-std=c\+\+98 .* -DCLASSROOM=1$/);
  assert.ok(records.every(row=>row.didExecute && row.verifiedAt));
});

test('复用观测重新派生标题和分支，损坏缓存降级为重新执行', t => {
  const a = {...defaultLesson, compiler:'clang-test'};
  const b = {...defaultLesson, id:'two', stdin:'two'};
  const f = fixture(t, [a,b], { '':result(), two:result() });
  let run = f.run('--fresh');
  assert.equal(run.status, 0, run.stderr);
  assert.match(f.calls().find(call=>call[0]==='')[1], /\/clang-test\/compile$/);
  const report = f.readJson('validation/execution.json');
  const old = report.entries[0];
  Object.assign(old, {title:'Old', executionPath:'feature-detection', standardFeatureNotExecuted:true});
  report.entries = [old];
  f.writeJson('validation/execution.json',report);
  const cache = path.join(f.root,'.agents/verify-examples/cache');
  for(const file of fs.readdirSync(cache)) fs.writeFileSync(path.join(cache,file),'{');
  run = f.run();
  assert.equal(run.status,0,run.stderr);
  assert.deepEqual(f.calls().map(call=>call[0]).slice(2),['two']);
  const {entries} = f.readJson('validation/execution.json');
  assert.deepEqual([entries[0].title,entries[0].executionPath,entries[0].verifiedAt],['Current','program',old.verifiedAt]);
});

test('本机按标注的标准编译和运行，并把编译器身份写入回执', t => {
  const f = fixture(t, [defaultLesson], {});
  const run = f.run('--minimum', '--cxx', process.env.CXX || 'c++');
  assert.equal(run.status, 0, run.stderr);
  const { validateReceipts } = require('./receipts.cjs');
  const report = f.readJson('validation/minimum-standards.json');
  validateReceipts(report, [defaultLesson], 'minimum');
  assert.match(report.records[0].compiler, /^local:/);
});

test('默认和练习门禁检查覆盖、最近失败及真实检测分支', t => {
  const official = {...defaultLesson, challenge:{cases}};
  const guarded = {...defaultLesson, id:'guarded', stdin:'guarded', fallbackOutputs:['unavailable']};
  const lessons = [official, guarded];
  const f = fixture(t, lessons, { '':result(), second:result(), third:result(), guarded:result('unavailable') });
  const { validateReceipts } = require('./receipts.cjs');
  let run = f.run('--cases','--fresh');
  assert.equal(run.status, 0, run.stderr);
  const defaults = f.readJson('validation/execution.json');
  validateReceipts(defaults, lessons, 'default');
  const practice = f.readJson('validation/practice-execution.json');
  validateReceipts(practice, lessons, 'practice');
  const missing = {...practice, entries:practice.entries.slice(1)};
  assert.throws(() => validateReceipts(missing, lessons, 'practice'), /缺少成功执行回执/);
  const wrong = {...defaults, entries:[defaults.entries[0], {...defaults.entries[1], output:'random other text'}]};
  assert.throws(() => validateReceipts(wrong, lessons, 'default'), /实际输出不符合/);
  f.writeJson('responses.json', { '':'offline', second:result(), third:result(), guarded:result('unavailable') });
  run = f.run('--lesson','one','--cases','--fresh');
  assert.equal(run.status, 1, run.stderr);
  assert.throws(() => validateReceipts(f.readJson('validation/practice-execution.json'), lessons, 'practice'), /最近验证未通过/);
  assert.throws(() => validateReceipts(f.readJson('validation/execution.json'), lessons, 'default'), /最近验证未通过/);
  const previousCalls = f.calls().length;
  f.writeJson('responses.json', { '':result() });
  run = f.run('--lesson','one','--cases');
  assert.equal(run.status, 0, run.stderr);
  assert.deepEqual(f.calls().slice(previousCalls).map(call => call[0]), ['']);
  validateReceipts(f.readJson('validation/practice-execution.json'), lessons, 'practice');
  validateReceipts(f.readJson('validation/execution.json'), lessons, 'default');
});
