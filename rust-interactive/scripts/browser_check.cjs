// Real browser acceptance. The server executes edited Rust; no mocked course or output.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const {spawnSync} = require('node:child_process');
const {createHash} = require('node:crypto');
const root = path.resolve(__dirname, '..');
const courseDefinition = JSON.parse(fs.readFileSync(path.join(root, 'content/course.json'), 'utf8'));
for (const file of ['index.html', 'app.js', 'editor.js', 'style.css']) {
  assert.ok(fs.existsSync(path.join(root, file)), `Missing Rust frontend: ${file}`);
}
if (process.argv.includes('--preflight')) {
  console.log('Rust frontend files exist');
  process.exit(0);
}
const {chromium} = require(process.env.PLAYWRIGHT_MODULE || 'playwright');
const base = process.env.RUST_TUTORIAL_URL || 'http://127.0.0.1:8770/';
const artifacts = path.resolve(process.env.RUST_UI_ARTIFACTS || path.join(root, '../.agents/rust-course/ui'));
const commandsOnly = process.argv.includes('--commands');
const draftsOnly = process.argv.includes('--drafts');
const projectsOnly = process.argv.includes('--projects');
const testControlsOnly = process.argv.includes('--test-controls');
const expectationsOnly = process.argv.includes('--expectations');
const navigationOnly = process.argv.includes('--navigation');
const directoryOnly = process.argv.includes('--directory-order');
const learningFlowOnly = process.argv.includes('--learning-flow');
const sidebarResizeOnly = process.argv.includes('--sidebar-resize');
const hierarchyOnly = process.argv.includes('--hierarchy');
const report = {checks: [], errors: [], warnings: [], externalRequests: []};
report.sourceSha256 = Object.fromEntries(['index.html', 'app.js', 'editor.js', 'style.css', 'scripts/browser_check.cjs'].map(file => [file, createHash('sha256').update(fs.readFileSync(path.join(root, file))).digest('hex')]));
const check = (name, fn) => fn().then(() => report.checks.push(name));

async function open(page, id) {
  await page.locator('.lesson-link[data-id="' + id + '"]').waitFor({state: 'attached'});
  if (await page.locator('#toggle-nav').isVisible() && await page.locator('#toggle-nav').getAttribute('aria-expanded') !== 'true') await page.locator('#toggle-nav').click();
  await page.evaluate(id => {
    const link = [...document.querySelectorAll('.lesson-link')].find(link => link.dataset.id === id);
    if (link) for (let parent = link.parentElement; parent !== document.querySelector('#lesson-list'); parent = parent.parentElement) {
      if (parent.tagName === 'DETAILS') parent.open = true;
    }
  }, id);
  await page.locator('.lesson-link[data-id="' + id + '"]').click();
  await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, id);
}
async function idle(page) {
  await page.waitForFunction(() => document.querySelector('#cancel').hidden, null, {timeout: 90000});
}
async function run(page, action = 'run') {
  await page.locator('#' + action).click();
  await page.waitForFunction(() => !document.querySelector('#cancel').hidden);
  await idle(page);
}
async function source(page, text) {
  await page.locator('#editor').fill(text);
}

async function verifyCommands(page, context, course, ids) {
  const id = ids.find(id => course.lessons[id].profile === 'std' && Object.keys(course.lessons[id].source_files).length === 1);
  assert.ok(id, 'A live standard-library lesson is required for the command UI check');
  const entry = course.lessons[id].entry;
  const operations = [
    {action: 'write', file: 'browser-proof.rs', from_file: entry},
    {action: 'assert-file', file: 'browser-proof.rs', contains: ['fn main']},
    {action: 'cargo', args: ['fmt', '--', '--check'], cwd: '.'},
    {action: 'cargo', args: ['build'], cwd: '.'},
    {action: 'assert-file', file: 'debug/lesson', artifact: true},
    {action: 'run-binary'},
  ];
  const variant = [{action: 'assert-file', file: 'absent-browser-artifact.txt', contains: ['must exist']}];
  // Decorate only live lesson metadata inside this isolated browser. Rust sources
  // still come from the real API; all operation receipts come from the real runner.
  await page.route('**/api/course*', async route => {
    const response = await route.fetch();
    const current = await response.json();
    current.lessons[id].commands = operations;
    current.lessons[id].action = 'doc-test';
    current.lessons[id].experiment = {file: entry, from: 'commands-current', to: 'commands-variant', prompt: '修改当前程序并验证操作失败回执。', commands: variant, expect: {exit_code: 1}};
    await route.fulfill({response, json: current});
  });
  const requests = [];
  page.on('request', request => { if (new URL(request.url()).pathname === '/api/run') requests.push(request.postDataJSON()); });
  await page.goto(base);
  await open(page, id);
  await idle(page);
  await page.locator('#automatic').uncheck();
  await check('read-only command sequence shows actions and artifact checks', async () => {
    assert.equal(await page.locator('#course-commands').count(), 1, 'Course operation sequence exists');
    assert.equal(await page.locator('#course-commands').isVisible(), true);
    assert.equal(await page.locator('#command-list > li').count(), operations.length);
    assert.match(await page.locator('#command-list').innerText(), /cargo fmt/);
    assert.match(await page.locator('#command-list').innerText(), /debug\/lesson/);
    assert.equal(await page.locator('#command-list input, #command-list textarea').count(), 0);
  });
  const edited = 'fn main() {\n    println!("commands-current");\n}\n';
  await source(page, edited);
  await check('manual check inspects current source without executing commands', async () => {
    requests.length = 0;
    await run(page, 'check');
    assert.equal(requests.at(-1).action, 'check');
    assert.ok(!requests.at(-1).commands, 'check request excludes course operations');
    assert.equal(await page.locator('#command-results > details').count(), 0);
  });
  await check('run follows doc-test action and shows each real operation receipt', async () => {
    const returned = page.waitForResponse(response => new URL(response.url()).pathname === '/api/run');
    await run(page);
    const result = await (await returned).json();
    assert.equal(requests.at(-1).action, 'doc-test');
    assert.deepEqual(requests.at(-1).commands, operations);
    assert.equal(result.phase, 'commands');
    assert.equal(result.commands.length, operations.length);
    assert.equal(result.stdout, 'commands-current\n');
    assert.equal(await page.locator('#output').textContent(), result.stdout);
    assert.equal(await page.locator('#command-results > details').count(), operations.length);
    assert.equal(result.commands[1].exists, true);
    assert.equal(result.commands[1].contents_match, true);
    assert.equal(result.commands[4].exists, true);
    assert.equal(result.commands[4].contents_match, true);
    assert.match(await page.locator('#command-results').innerText(), /退出码.*0/);
    report.commandReceipts = result.commands;
  });
  await check('keyboard run uses the declared action and source edit clears stale receipts', async () => {
    await source(page, edited.replace('commands-current', 'commands-current-keyboard'));
    assert.equal(await page.locator('#command-results > details').count(), 0);
    const returned = page.waitForResponse(response => new URL(response.url()).pathname === '/api/run');
    await page.locator('#editor').focus();
    await page.keyboard.press('ControlOrMeta+Enter');
    const result = await (await returned).json();
    await idle(page);
    assert.equal(requests.at(-1).action, 'doc-test');
    assert.equal(result.stdout, 'commands-current-keyboard\n');
  });
  await check('automatic check excludes commands and discards operation receipts', async () => {
    await page.locator('#automatic').check();
    await source(page, edited);
    await page.waitForFunction(() => document.querySelector('#syntax-status').textContent.includes('通过'), null, {timeout: 90000});
    assert.equal(requests.at(-1).action, 'check');
    assert.ok(!requests.at(-1).commands);
    assert.equal(await page.locator('#command-results > details').count(), 0);
    await page.locator('#automatic').uncheck();
  });
  await check('experiment commands show the real nonzero failure', async () => {
    await page.locator('#apply-variant').click();
    assert.equal(await page.locator('#command-list > li').count(), variant.length);
    const returned = page.waitForResponse(response => new URL(response.url()).pathname === '/api/run');
    await run(page);
    const result = await (await returned).json();
    assert.deepEqual(requests.at(-1).commands, variant);
    assert.equal(result.exit_code, 1);
    assert.equal(result.commands[0].exists, false);
    assert.equal(result.commands[0].contents_match, false);
    assert.match(await page.locator('#command-results').innerText(), /失败/);
    assert.match(await page.locator('#run-status').innerText(), /失败/);
    assert.equal(await page.locator('#output').textContent(), result.stdout);
    report.commandFailure = result.commands;
  });
  await page.locator('#command-receipts').evaluate(e => { e.open = true; });
  await page.screenshot({path: path.join(artifacts, 'commands-desktop.png'), fullPage: true});
  await page.setViewportSize({width: 390, height: 844});
  await check('390px command receipts remain readable without page overflow', async () => {
    await page.locator('#show-editor').click();
    assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1));
    await page.screenshot({path: path.join(artifacts, 'commands-mobile.png'), fullPage: true});
  });
  await page.setViewportSize({width: 1440, height: 1000});
  await check('restore and switching lessons restore the original operation sequence', async () => {
    await page.locator('#restore').click();
    assert.equal(await page.locator('#command-list > li').count(), operations.length);
    assert.equal(await page.locator('#command-results > details').count(), 0);
    const other = ids.find(other => other !== id && !course.lessons[other].commands?.length);
    if (other) {
      await open(page, other);
      assert.equal(await page.locator('#course-commands').isVisible(), false);
      await open(page, id);
      assert.equal(await page.locator('#command-list > li').count(), operations.length);
    }
  });
  assert.deepEqual(report.errors, []);
  assert.deepEqual(report.externalRequests, []);
  report.scope = 'Command UI only; one live lesson temporarily decorated in the browser; all receipts executed by the real local runner.';
  report.status = 'passed';
}

async function verifyDrafts(page, context, course) {
  const candidates = domain => course.domains.find(item => item.id === domain)?.lessons.filter(id => {
    const lesson = course.lessons[id];
    return lesson.profile === 'std' && lesson.action === 'run' && Object.keys(lesson.source_files).length === 1 && lesson.quiz?.options.length > 1;
  }) || [];
  const [a, b] = [candidates('01-foundations')[0], candidates('02-functions-control')[0]];
  assert.ok(a && b, 'Two current stable foundations/control lessons are required');
  const snapshot = structuredClone(course);
  // Keep the current real course snapshot stable while authors work. Version
  // tests change only this isolated browser response, never lesson files on disk.
  await page.route('**/api/course*', route => route.fulfill({json: snapshot}));
  const requests = [];
  page.on('request', request => { if (new URL(request.url()).pathname === '/api/run') requests.push(request.postDataJSON()); });
  const originalA = course.lessons[a].source_files[course.lessons[a].entry];
  const originalB = course.lessons[b].source_files[course.lessons[b].entry];
  const draftA = originalA + '\n// browser draft A\n';
  const draftB = originalB + '\n// browser draft B\n';
  const answerA = (course.lessons[a].quiz.answer + 1) % course.lessons[a].quiz.options.length;
  const answerB = course.lessons[b].quiz.answer;
  const inputs = async (input, args) => {
    await page.locator('#input-detail').evaluate(e => { e.open = true; });
    await page.locator('#input').fill(input); await page.locator('#args').fill(args);
  };
  const storage = () => page.evaluate(() => Object.fromEntries(Object.keys(localStorage).map(key => [key, JSON.parse(localStorage.getItem(key))])));
  const checkState = async (code, input, args, answer) => {
    assert.equal(await page.locator('#editor').inputValue(), code);
    assert.equal(await page.locator('#input').inputValue(), input);
    assert.equal(await page.locator('#args').inputValue(), args);
    assert.equal(await page.locator('#quiz-options [aria-pressed="true"]').count(), answer === null ? 0 : 1);
    if (answer !== null) assert.equal(await page.locator('#quiz-options button').nth(answer).getAttribute('aria-pressed'), 'true');
  };
  await page.goto(base); await open(page, a); await idle(page);
  await page.locator('#automatic').uncheck(); await page.locator('#clear-progress').click();
  const initialRequests = requests.length;
  await check('draft source, stdin, raw args, and quiz choice survive round-trip navigation', async () => {
    await source(page, draftA); await inputs('input A\n', '["A argument"]');
    await page.locator('#quiz-options button').nth(answerA).click();
    await page.locator('#mark-complete').click();
    await open(page, b); await source(page, draftB); await inputs('input B\n', '["B argument"]');
    await page.locator('#quiz-options button').nth(answerB).click();
    await open(page, a); await checkState(draftA, 'input A\n', '["A argument"]', answerA);
    assert.equal(requests.length, initialRequests, 'Saving drafts does not call the compiler');
  });
  await check('refresh restores drafts, quiz selection, progress, and check preference', async () => {
    await page.reload(); await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, a);
    await checkState(draftA, 'input A\n', '["A argument"]', answerA);
    assert.equal(await page.locator('#automatic').isChecked(), false);
    assert.match(await page.locator('#progress-text').innerText(), /^1 \/ /);
    assert.equal(requests.length, initialRequests);
    await inputs('input A\n', '["unfinished');
    await page.reload(); await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, a);
    assert.equal(await page.locator('#args').inputValue(), '["unfinished');
    await inputs('input A\n', '["A argument"]');
  });
  await check('only source and input state is saved, never execution output or diagnostics', async () => {
    await run(page);
    assert.equal(await page.locator('#output').textContent(), course.lessons[a].expected);
    const stored = await storage();
    const forbidden = new Set(['stdout', 'stderr', 'diagnostics', 'exit_code', 'seconds']);
    const inspect = value => { if (value && typeof value === 'object') for (const [key, child] of Object.entries(value)) { assert.ok(!forbidden.has(key), 'No persisted ' + key); inspect(child); } };
    inspect(stored);
    assert.ok(stored['rust-interactive.draft.v1:' + a].drafts.some(draft => typeof draft.source_signature === 'string' && draft.files[course.lessons[a].entry] === draftA));
    await page.reload(); await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, a);
    assert.equal(await page.locator('#diagnostic-list').textContent(), '');
    assert.equal(await page.locator('#run-status').textContent(), '');
    assert.match(await page.locator('#output').textContent(), /运行当前代码/);
  });
  await check('restore clears only this lesson draft and inputs, preserving other lessons and progress', async () => {
    await page.locator('#restore').click();
    await checkState(originalA, course.lessons[a].input || '', JSON.stringify(course.lessons[a].args || []), answerA);
    assert.ok(!(await storage())['rust-interactive.draft.v1:' + a]);
    assert.match(await page.locator('#progress-text').innerText(), /^1 \/ /);
    await open(page, b); await checkState(draftB, 'input B\n', '["B argument"]', answerB);
  });
  const revisedSource = originalB + '\n// browser source revision\n';
  snapshot.lessons[b].source_files[course.lessons[b].entry] = revisedSource;
  snapshot.lessons[b].quiz.question += '（浏览器版本变化验证）';
  await check('source and quiz changes preserve old draft but do not apply it or its answer silently', async () => {
    await page.reload(); await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, b);
    await checkState(revisedSource, course.lessons[b].input || '', JSON.stringify(course.lessons[b].args || []), null);
    assert.equal(await page.locator('#draft-notice').isVisible(), true);
    assert.match(await page.locator('#draft-notice').innerText(), /课件源码或起始工程已更新/);
    assert.match(await page.locator('#quiz-version-note').innerText(), /题目已更新/);
    assert.ok((await storage())['rust-interactive.draft.v1:' + b].drafts.some(draft => draft.files[course.lessons[b].entry] === draftB));
    await page.screenshot({path: path.join(artifacts, 'draft-source-update.png'), fullPage: true});
  });
  await check('manual recovery keeps the old source signature and updated quiz unanswered', async () => {
    await page.locator('#restore-previous-draft').click();
    await checkState(draftB, 'input B\n', '["B argument"]', null);
    assert.match(await page.locator('#draft-notice').innerText(), /旧版草稿/);
    await source(page, draftB + '// old version edit\n');
    await page.reload(); await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, b);
    assert.equal(await page.locator('#editor').inputValue(), revisedSource);
    await source(page, revisedSource + '// new version draft\n');
    await open(page, a); await open(page, b);
    assert.equal(await page.locator('#editor').inputValue(), revisedSource + '// new version draft\n');
    const drafts = (await storage())['rust-interactive.draft.v1:' + b].drafts;
    assert.equal(drafts.length, 2);
    assert.notEqual(drafts[0].source_signature, drafts[1].source_signature);
    await page.locator('#restore-previous-draft').click();
    assert.equal(await page.locator('#editor').inputValue(), draftB + '// old version edit\n');
  });
  await check('switching during real execution preserves the draft and discards obsolete output', async () => {
    await open(page, a); await source(page, 'fn main() { loop { std::thread::yield_now(); } }');
    await page.locator('#run').click(); await page.waitForFunction(() => !document.querySelector('#cancel').hidden);
    await open(page, b); await idle(page);
    assert.equal(await page.locator('#editor').inputValue(), revisedSource + '// new version draft\n');
    await source(page, 'fn main() { println!("current B draft"); }');
    await run(page); assert.equal(await page.locator('#output').textContent(), 'current B draft\n');
    await open(page, a); assert.match(await page.locator('#editor').inputValue(), /loop/);
    assert.equal(await page.locator('#run-status').textContent(), '');
  });
  assert.deepEqual(report.errors, []); assert.deepEqual(report.externalRequests, []);
  assert.equal(requests.length, initialRequests + 3, 'Only the three explicit runs contact the compiler during persistence checks');
  report.explicitRuntimeRequests = requests.length - initialRequests;
  report.lessonsVisited = [a, b]; report.scope = 'Draft persistence and obsolete results only; two real current foundations/control lessons, isolated browser source/quiz revision test.';
  report.status = 'passed';
}

async function verifyProjects(page, context, course, ids) {
  const projectId = 'engineering-056';
  const project = course.lessons[projectId];
  assert.ok(project?.challenge, 'The real CLI project lesson is present');
  await page.route('**/api/course*', route => route.fulfill({json: course}));
  const accept = async () => {
    const returned = page.waitForResponse(response => new URL(response.url()).pathname === '/api/run');
    await page.locator('#run-challenge').click();
    const response = await returned; const result = await response.json();
    (report.acceptanceReceipts ||= []).push({http_status: response.status(), result});
    assert.equal(response.status(), 200, JSON.stringify(result)); await idle(page); return result;
  };
  const tab = async file => page.locator('#file-tabs [data-file="' + file + '"]').click();
  const applyReference = async lesson => {
    for (const file of Object.keys(lesson.challenge.source_files)) {
      if (!lesson.challenge.readonly_files?.includes(file) && lesson.source_files[file] !== undefined) {
        await tab(file); await source(page, lesson.source_files[file]);
      }
    }
  };
  await page.goto(base); await page.locator('#automatic').uncheck(); await open(page, projectId); await idle(page);
  await check('project goal, hint, starter, reference, and acceptance actions are present', async () => {
    assert.equal(await page.locator('#challenge').count(), 1, 'Project learning section exists');
    assert.equal(await page.locator('#challenge').isVisible(), true);
    assert.equal(await page.locator('#challenge-goal').textContent(), project.challenge.goal);
    assert.equal(await page.locator('#challenge-hint').textContent(), project.challenge.hint);
    assert.ok(Object.keys(project.challenge.source_files || {}).length, 'Live API supplies the complete starter files');
    await page.locator('#load-starter').click();
    assert.equal(await page.locator('#editor').inputValue(), project.challenge.source_files[project.challenge.entry]);
    assert.equal(await page.locator('#file-tabs [data-file]').count(), Object.keys(project.challenge.source_files).length);
  });
  await check('acceptance file can be read but typing and editor indentation cannot change it', async () => {
    const file = project.challenge.readonly_files[0]; await tab(file);
    assert.equal(await page.locator('#editor').evaluate(e => e.readOnly), true);
    const original = await page.locator('#editor').inputValue(); await page.locator('#editor').focus();
    await page.keyboard.press('ControlOrMeta+End'); await page.keyboard.press('Enter'); await page.keyboard.press('Tab');
    await page.locator('#editor').focus(); await page.keyboard.type('changed test');
    assert.equal(await page.locator('#editor').inputValue(), original);
    await tab(project.challenge.entry); assert.equal(await page.locator('#editor').evaluate(e => e.readOnly), false);
  });
  await check('real CLI starter fails its declared acceptance test', async () => {
    const result = await accept(); assert.notEqual(result.exit_code, 0);
    assert.match(result.stdout + result.stderr, /equal_counts_use_ascending_word_order/);
    assert.match(await page.locator('#run-status').textContent(), /失败/);
    report.cliStarter = {exit_code: result.exit_code, phase: result.phase, stdout: result.stdout, stderr: result.stderr};
  });
  const other = ids.find(id => id.startsWith('foundations-') && Object.keys(course.lessons[id].source_files).length === 1);
  let otherDraft;
  await check('starter workspace and readonly mode survive lesson round-trip and refresh', async () => {
    await open(page, other); otherDraft = await page.locator('#editor').inputValue() + '\n// keep other lesson draft\n'; await source(page, otherDraft);
    await open(page, projectId); assert.equal(await page.locator('#editor').inputValue(), project.challenge.source_files[project.challenge.entry]);
    await page.reload(); await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, projectId);
    assert.equal(await page.locator('#editor').inputValue(), project.challenge.source_files[project.challenge.entry]);
    await tab(project.challenge.readonly_files[0]); assert.equal(await page.locator('#editor').evaluate(e => e.readOnly), true);
    await tab(project.challenge.entry);
  });
  await check('reference viewer leaves starter intact and edited reference passes real acceptance', async () => {
    const original = await page.locator('#editor').inputValue(); await page.locator('#show-reference').click();
    assert.equal(await page.locator('#reference-files pre[data-file="' + project.challenge.entry + '"]').textContent(), project.source_files[project.challenge.entry]);
    assert.equal(await page.locator('#editor').inputValue(), original);
    await applyReference(project); const result = await accept(); assert.equal(result.exit_code, 0, result.stderr);
    assert.match(result.stdout, /test result: ok/);
    report.cliReference = {exit_code: result.exit_code, phase: result.phase, stdout: result.stdout};
    await page.screenshot({path: path.join(artifacts, 'project-cli.png'), fullPage: true});
  });
  await check('return to original clears only this project draft and preserves another lesson', async () => {
    await page.locator('#restore-challenge').click();
    assert.equal(await page.locator('#editor').inputValue(), project.source_files[project.entry]);
    assert.equal(await page.locator('#editor').evaluate(e => e.readOnly), false);
    assert.equal(await page.evaluate(id => localStorage.getItem('rust-interactive.draft.v1:' + id), projectId), null);
    await open(page, other); assert.equal(await page.locator('#editor').inputValue(), otherDraft);
  });
  const supplementId = ['supplements-024', 'supplements-039', 'supplements-040'].find(id => course.lessons[id]?.challenge?.source_files);
  if (supplementId) await check('supplementary project starter and reference run through its real declared entry', async () => {
    const supplement = course.lessons[supplementId]; await open(page, supplementId); await page.locator('#load-starter').click();
    assert.equal(await page.locator('#editor').inputValue(), supplement.challenge.source_files[supplement.challenge.entry]);
    const starter = await accept(); assert.notEqual(starter.exit_code, 0);
    await applyReference(supplement); const reference = await accept(); assert.equal(reference.exit_code, 0, reference.stderr);
    assert.equal(reference.stdout, supplement.expected);
    report.supplement = {id: supplementId, action: supplement.challenge.test_action, starter_exit_code: starter.exit_code, reference_exit_code: reference.exit_code, stdout: reference.stdout};
    await page.screenshot({path: path.join(artifacts, 'project-supplement.png'), fullPage: true});
  });
  assert.deepEqual(report.errors, []); assert.deepEqual(report.externalRequests, []);
  report.scope = 'Project UI and related draft paths only; complete live starter/reference files and real acceptance execution.';
  report.status = 'passed';
}

async function verifyTestControls(page, context, course, onlyExpectations = false) {
  const snapshot = structuredClone(course);
  // Keep all expected literals from the current course; exercise both permitted
  // scalar/list representations without changing their meaning or any source.
  const stdoutIds = Object.keys(snapshot.lessons).filter(id => id.startsWith('engineering-') && snapshot.lessons[id].experiment?.expect?.stdout_contains);
  const stderrId = Object.keys(snapshot.lessons).find(id => snapshot.lessons[id].experiment?.expect?.stderr_contains);
  const scalarStderrId = Object.keys(snapshot.lessons).find(id => id !== stderrId && typeof snapshot.lessons[id].experiment?.expect?.stderr_contains === 'string');
  const warningIds = Object.keys(snapshot.lessons).filter(id => snapshot.lessons[id].experiment?.expect?.warnings?.length);
  assert.ok(stdoutIds.length && stderrId && warningIds.length);
  const listStdoutId = stdoutIds.at(-1);
  snapshot.lessons[listStdoutId].experiment.expect.stdout_contains = [snapshot.lessons[listStdoutId].experiment.expect.stdout_contains].flat();
  snapshot.lessons[stderrId].experiment.expect.stderr_contains = [snapshot.lessons[stderrId].experiment.expect.stderr_contains].flat();
  await page.route('**/api/course*', route => route.fulfill({json: snapshot}));
  const requests = [];
  page.on('request', request => { if (new URL(request.url()).pathname === '/api/run') requests.push(request.postDataJSON()); });
  await page.goto(base); await page.locator('#automatic').uncheck(); await open(page, 'foundations-002'); await idle(page);
  await check('directory order remains identical to the complete API course while checking test controls', async () => {
    const expected = snapshot.domains.flatMap(domain => domain.lessons);
    assert.deepEqual(await page.locator('.lesson-link').evaluateAll(links => links.map(link => link.dataset.id)), expected);
    report.directoryLessons = expected.length;
  });
  if (!onlyExpectations) {
    const lesson = snapshot.lessons['foundations-002'];
    await page.locator('#restore').click();
    await check('the unchanged engineering example runs through its real course recipe', async () => {
      const returned = page.waitForResponse(response => new URL(response.url()).pathname === '/api/run');
      await run(page); const result = await (await returned).json(); report.pristineRun = {request: requests.at(-1), result};
      assert.equal(result.exit_code, 0, result.stderr); assert.equal(result.stdout, lesson.expected);
    });
    const added = lesson.source_files[lesson.entry] + '\n#[cfg(test)]\n#[test]\nfn browser_deliberate_test_failure() { panic!("browser test must fail"); }\n';
    await source(page, added);
    await check('ordinary test ignores lesson recipe and executes a deliberately failing Rust test', async () => {
      const returned = page.waitForResponse(response => new URL(response.url()).pathname === '/api/run');
      await run(page, 'test'); const result = await (await returned).json();
      report.failingTest = {request: requests.at(-1), result};
      assert.notEqual(result.exit_code, 0, 'The explicit test must fail instead of running the successful build recipe');
      assert.equal(requests.at(-1).action, 'test'); assert.ok(!requests.at(-1).commands, 'Explicit test excludes course commands');
      assert.match(result.stdout + result.stderr, /browser_deliberate_test_failure/);
      assert.match(result.stdout, /FAILED/); assert.match(await page.locator('#run-status').textContent(), /失败/);
    });
    await check('ordinary run preserves its build recipe and succeeds with the same edited source', async () => {
      const returned = page.waitForResponse(response => new URL(response.url()).pathname === '/api/run');
      await run(page); const result = await (await returned).json(); report.normalRun = {request: requests.at(-1), result};
      assert.equal(result.exit_code, 0, result.stderr); assert.deepEqual(requests.at(-1).commands, lesson.commands);
      assert.equal(result.stdout, lesson.expected); assert.equal(await page.locator('#output').textContent(), result.stdout);
    });
  }
  await check('engineering failure expectations identify stdout without inventing Cargo stderr', async () => {
    for (const id of stdoutIds) {
      await open(page, id); const expect = snapshot.lessons[id].experiment.expect;
      const rendered = await page.locator('#experiment-expected').textContent();
      assert.match(rendered, /标准输出应包含/);
      for (const value of [expect.stdout_contains].flat()) assert.ok(rendered.includes(value));
      if (!expect.stderr && !expect.stderr_contains) assert.ok(!rendered.includes('标准错误'), 'No invented stderr expectation for ' + id);
    }
    report.engineeringStdoutExpectations = stdoutIds;
  });
  await check('stderr strings or lists and warning lists remain visible in experiment expectations', async () => {
    for (const id of [stderrId, scalarStderrId].filter(Boolean)) {
      await open(page, id); const rendered = await page.locator('#experiment-expected').textContent();
      assert.match(rendered, /标准错误应包含/);
      for (const value of [snapshot.lessons[id].experiment.expect.stderr_contains].flat()) assert.ok(rendered.includes(value));
    }
    for (const id of warningIds) {
      await open(page, id); const warningText = await page.locator('#experiment-expected').textContent();
      assert.match(warningText, /警告/);
      for (const value of snapshot.lessons[id].experiment.expect.warnings) assert.ok(warningText.includes(value));
    }
    report.warningExpectations = warningIds;
  });
  assert.deepEqual(report.errors, []); assert.deepEqual(report.externalRequests, []);
  report.scope = 'Explicit-test recipe isolation and expectation formatting only; current foundations-002 source and unchanged course expectation literals.';
  report.status = 'passed';
}

async function verifyNavigation(page, context, course, ids, editorListeners) {
  assert.equal(ids.length, courseDefinition.target_count, 'Formal navigation acceptance requires the current course target count');
  const requests = [];
  page.on('request', request => { if (new URL(request.url()).pathname === '/api/run') requests.push(request.postDataJSON()); });
  await page.goto(base); await page.locator('#automatic').uncheck(); await open(page, ids[0]);
  assert.deepEqual(await page.locator('.lesson-link').evaluateAll(links => links.map(link => link.dataset.id)), ids, 'Full directory DOM order equals the API order');
  await page.evaluate(() => { window.rustNavigationEditor = document.getElementById('editor'); });
  const initialListeners = await editorListeners();
  report.courseSha256 = createHash('sha256').update(JSON.stringify(course)).digest('hex');
  report.navigation = [];
  for (const [name, viewport] of [['desktop', {width: 1440, height: 1000}], ['mobile', {width: 390, height: 844}]]) {
    await page.setViewportSize(viewport);
    await check(`title link opens the first lesson and browser history preserves drafts at ${viewport.width}px`, async () => {
      const id = 'foundations-002';
      await open(page, id);
      const draft = course.lessons[id].source_files[course.lessons[id].entry] + '\n// navigation draft\n';
      await source(page, draft);
      await page.locator('.brand').click();
      await page.waitForFunction(id => !location.hash && document.querySelector('[aria-current="page"]')?.dataset.id === id && !document.querySelector('#editor').disabled, ids[0]);
      assert.equal(await page.locator('#lesson-title').textContent(), course.lessons[ids[0]].title);
      assert.equal(await page.locator('#editor').inputValue(), course.lessons[ids[0]].source_files[course.lessons[ids[0]].entry]);
      await page.goBack();
      await page.waitForFunction(id => location.hash === '#' + id && document.querySelector('[aria-current="page"]')?.dataset.id === id && !document.querySelector('#editor').disabled, id);
      assert.equal(await page.locator('#editor').inputValue(), draft);
      await page.locator('#restore').click();
      await page.goForward();
      await page.waitForFunction(id => !location.hash && document.querySelector('[aria-current="page"]')?.dataset.id === id && !document.querySelector('#editor').disabled, ids[0]);
      await page.locator('.brand').click();
      assert.equal(await page.locator('#lesson-title').textContent(), course.lessons[ids[0]].title);
    });
    await check(`all ${ids.length} lessons navigate with synchronized source, line numbers, and no editor replacement at ${viewport.width}px`, async () => {
      for (const [index, id] of ids.entries()) {
        await open(page, id);
        const lesson = course.lessons[id];
        const current = await page.locator('#editor').inputValue();
        assert.equal(current, lesson.source_files[lesson.entry], id + ' source');
        assert.equal(await page.locator('#lesson-title').textContent(), lesson.title);
        assert.equal(await page.locator('#steps details[open]').count(), 1);
        assert.equal(await page.locator('#gutter button').count(), current.split('\n').length);
        assert.equal(await page.locator('#highlight .code-row').count(), current.split('\n').length);
        assert.equal(await page.evaluate(() => window.rustNavigationEditor === document.getElementById('editor')), true);
        if ((index + 1) % 96 === 0) console.log(`Navigation ${name}: ${index + 1} / ${ids.length}`);
      }
      assert.deepEqual(await editorListeners(), initialListeners);
      report.navigation.push({viewport, lessons: ids.length, editorListeners: await editorListeners()});
    });
    await open(page, ids[0]);
    if (name === 'mobile') {
      await check('390px code/lesson jumps and keyboard navigation drawer preserve layout', async () => {
        await page.locator('#show-editor').click(); await page.waitForFunction(() => document.querySelector('#workbench').getBoundingClientRect().top < 100);
        await page.locator('#show-lesson').click(); await page.locator('#toggle-nav').click();
        assert.equal(await page.locator('#toggle-nav').getAttribute('aria-expanded'), 'true');
        await page.keyboard.press('Escape');
        assert.equal(await page.locator('#toggle-nav').getAttribute('aria-expanded'), 'false');
        await page.waitForFunction(() => document.querySelector('#sidebar').getBoundingClientRect().right <= 0);
        assert.equal(await page.locator('#sidebar').evaluate(e => e.inert), true);
        assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1));
      });
    }
    await page.screenshot({path: path.join(artifacts, `navigation-${name}.png`), fullPage: true});
  }
  assert.deepEqual(requests, [], 'Navigation with auto check disabled does not compile examples');
  assert.deepEqual(report.errors, []); assert.deepEqual(report.externalRequests, []);
  report.runtimeRequests = requests.length;
  report.scope = `Formal ${ids.length}-lesson navigation at both 1440px and 390px, editor listener lifetime and source/gutter alignment; execution verified separately.`;
  report.status = 'passed';
}

async function verifyDirectory(page, course, ids) {
  await page.goto(base); await page.locator('#automatic').uncheck(); await open(page, ids[0]);
  await check('every leaf in the rendered directory follows the exact API prerequisite order', async () => {
    const actual = await page.locator('.lesson-link').evaluateAll(links => links.map(link => link.dataset.id));
    const mismatch = actual.findIndex((id, index) => id !== ids[index]);
    report.directory = {apiLessons: ids.length, domLessons: actual.length, firstMismatch: mismatch, expected: ids[mismatch], actual: actual[mismatch]};
    assert.deepEqual(actual, ids, 'Directory order must preserve the source order');
  });
  await check('hierarchy numbers are unique and ownership categories have no continuations', async () => {
    const numbers = await page.locator('.lesson-link .nav-number').allTextContents();
    assert.equal(numbers.length, ids.length); assert.equal(new Set(numbers).size, ids.length);
    assert.ok(numbers.every(number => /^\d+\.\d+\.\d+(?:\.\d+)?$/.test(number)));
    const categories = await page.locator('.category-group > summary .category-number').allTextContents();
    assert.ok(categories.length > 0 && categories.every(number => /^\d+\.\d+$/.test(number)));
    const ownership = page.locator('.domain-group[data-domain="03-ownership"] .category-group');
    const labels = await ownership.locator('summary').allTextContents();
    assert.ok(labels.length > 0 && labels.every(label => !label.includes('续段')));
    const ownershipCategories = await ownership.evaluateAll(groups => groups.map(group => group.dataset.category));
    assert.equal(ownershipCategories.length, new Set(ownershipCategories).size);
  });
  await check('expand and collapse all preserve the lesson, search, and non-directory state at both widths', async () => {
    for (const viewport of [{width: 1440, height: 1000}, {width: 390, height: 844}]) {
      await page.setViewportSize(viewport);
      await page.goto(new URL('#supplements-028', base).href);
      await page.waitForFunction(() => document.querySelector('[aria-current="page"]')?.dataset.id === 'supplements-028' && !document.querySelector('#editor').disabled);
      await page.locator('#automatic').uncheck();
      if (viewport.width === 390) await page.locator('#toggle-nav').click();
      const state = () => page.evaluate(() => ({
        hash: location.hash, current: document.querySelector('[aria-current="page"]').dataset.id,
        source: document.querySelector('#editor').value, input: document.querySelector('#input').value,
        args: document.querySelector('#args').value, output: document.querySelector('#output').textContent,
        details: [...document.querySelectorAll('details')].filter(e => !e.closest('#lesson-list')).map(e => e.open),
        storage: {...localStorage}, drawer: document.querySelector('#toggle-nav').getAttribute('aria-expanded'),
      }));
      const directory = page.locator('#lesson-list details');
      assert.ok(await directory.count() > 15);
      for (const query of ['', 'HTTP消息与头字段', 'no-matching-lesson-xyz']) {
        await page.locator('#search').fill(query);
        const before = await state();
        const hidden = await page.locator('#lesson-list [hidden]').count();
        for (const [button, expanded] of [['expand-all', true], ['collapse-all', false]]) {
          const control = page.locator('#' + button);
          assert.equal(await control.getAttribute('aria-controls'), 'lesson-list');
          await control.focus(); await page.keyboard.press(expanded ? 'Enter' : 'Space');
          assert.ok(await directory.evaluateAll((groups, open) => groups.every(e => e.open === open), expanded));
          assert.equal(await page.locator('#search').inputValue(), query);
          assert.equal(await page.locator('#lesson-list [hidden]').count(), hidden);
          assert.deepEqual(await state(), before);
          // Repeated activation is harmless, including an empty search result.
          await control.click();
          assert.ok(await directory.evaluateAll((groups, open) => groups.every(e => e.open === open), expanded));
          assert.deepEqual(await state(), before);
        }
      }
      await page.locator('#search').fill('');
      await page.locator('#collapse-all').click();
      await page.locator('#next').click();
      await page.waitForFunction(() => document.querySelector('[aria-current="page"]')?.dataset.id === 'supplements-066');
      assert.ok(await page.locator('.lesson-link[data-id="supplements-066"]').evaluate(link => {
        for (let p = link.parentElement; p.id !== 'lesson-list'; p = p.parentElement) if (p.tagName === 'DETAILS' && !p.open) return false;
        return true;
      }), 'Lesson navigation still opens the selected ancestors after collapse all');
      if (viewport.width === 390 && await page.locator('#toggle-nav').getAttribute('aria-expanded') !== 'true') await page.locator('#toggle-nav').click();
      await page.locator('#expand-all').click();
      assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1));
      await page.screenshot({path: path.join(artifacts, 'expand-all-' + viewport.width + '.png'), fullPage: true});
    }
  });
  await check('single-topic categories use direct third-level lessons at both widths', async () => {
    for (const viewport of [{width: 1440, height: 1000}, {width: 390, height: 844}]) {
      await page.setViewportSize(viewport);
      await page.goto(new URL('#supplements-028', base).href);
      await page.waitForFunction(() => document.querySelector('[aria-current="page"]')?.dataset.id === 'supplements-028' && !document.querySelector('#editor').disabled);
      await page.locator('#automatic').uncheck();
      if (viewport.width === 390) await page.locator('#toggle-nav').click();
      const web = page.locator('.domain-group[data-domain="15-axum-web"]');
      for (const [category, prefix] of [['HTTP消息与头字段', '15.01'], ['路由匹配与方法分派', '15.02']]) {
        const group = web.locator('.category-group[data-category="' + category + '"]');
        assert.equal(await group.locator('.topic-group').count(), 0);
        assert.deepEqual(await group.locator(':scope > .lesson-link .nav-number').allTextContents(),
          [1, 2, 3, 4, 5].map(n => prefix + '.' + String(n).padStart(2, '0')));
        await page.locator('#search').fill(category);
        assert.equal(await page.locator('.lesson-link:visible').count(), 5);
        assert.equal(await group.getAttribute('open'), '');
        await group.locator(':scope > summary').focus(); await page.keyboard.press('Enter');
        assert.equal(await group.getAttribute('open'), null);
        await page.keyboard.press('Enter'); assert.equal(await group.getAttribute('open'), '');
      }
      await page.locator('#search').fill('');
      assert.equal(await web.locator('.topic-group').count(), 6, 'Meaningful multiple subtopics remain');
      await open(page, 'supplements-028');
      await page.locator('#steps details').first().locator('[data-focus]').click();
      assert.ok(await page.locator('#gutter .focused').count() > 0);
      await page.locator('#next').click();
      await page.waitForFunction(() => document.querySelector('[aria-current="page"]')?.dataset.id === 'supplements-066');
      await page.locator('#previous').click();
      await page.waitForFunction(() => document.querySelector('[aria-current="page"]')?.dataset.id === 'supplements-028');
      assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1));
      await page.screenshot({path: path.join(artifacts, 'direct-third-level-' + viewport.width + '.png'), fullPage: true});
    }
  });
  await check('next and previous follow the same API order across the library category boundary', async () => {
    const index = ids.indexOf('library-015'); assert.ok(index >= 0 && index + 1 < ids.length);
    await open(page, ids[index]); await page.locator('#next').click();
    await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, ids[index + 1]);
    await page.locator('#previous').click();
    await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, ids[index]);
    report.directoryBoundary = [ids[index], ids[index + 1]];
  });
  assert.deepEqual(report.errors, []); assert.deepEqual(report.externalRequests, []);
  report.scope = 'All directory leaves compared with current API order; hierarchy labels and adjacent library navigation only, no full-course execution.';
  report.status = 'passed';
}

async function verifySidebarResize(page, course) {
  await page.goto(new URL('#foundations-002', base).href);
  await page.waitForFunction(() => document.querySelector('[aria-current="page"]')?.dataset.id === 'foundations-002' && !document.querySelector('#editor').disabled);
  await page.locator('#automatic').uncheck();
  const handle = page.locator('#sidebar-resizer');
  const width = () => page.locator('#sidebar').evaluate(element => element.getBoundingClientRect().width);
  const drag = async delta => {
    const box = await handle.boundingBox();
    assert.ok(box);
    await page.mouse.move(box.x + box.width / 2, box.y + 30);
    await page.mouse.down();
    await page.mouse.move(box.x + box.width / 2 + delta, box.y + 30, {steps: 5});
    await page.mouse.up();
    assert.equal(await page.evaluate(() => document.body.classList.contains('resizing-sidebar')), false);
  };
  const noOverflow = async () => assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1));
  await check('sidebar edge drags in both directions without changing source or lesson', async () => {
    assert.equal(await width(), 250);
    const source = await page.locator('#editor').inputValue();
    await drag(90); assert.equal(await width(), 340);
    await drag(-60); assert.equal(await width(), 280);
    assert.equal(await page.locator('#editor').inputValue(), source);
    assert.equal(await page.locator('[aria-current="page"]').getAttribute('data-id'), 'foundations-002');
    await page.locator('#sidebar').evaluate(element => { element.scrollTop = element.scrollHeight; });
    await drag(20); assert.equal(await width(), 300);
    await noOverflow();
  });
  await check('keyboard adjustment and drag respect sidebar limits', async () => {
    await handle.focus(); await page.keyboard.press('ArrowRight'); assert.equal(await width(), 310);
    await page.keyboard.press('ArrowLeft'); assert.equal(await width(), 300);
    await page.keyboard.press('End'); assert.equal(await width(), 420);
    await drag(600); assert.equal(await width(), 420);
    await handle.focus(); await page.keyboard.press('Home'); assert.equal(await width(), 180);
    await drag(-150); assert.equal(await width(), 180);
    assert.equal(await handle.getAttribute('aria-valuenow'), '180');
    await noOverflow();
  });
  await check('viewport resizing preserves minimum content widths and centered-layout dragging', async () => {
    for (const viewportWidth of [951, 1150, 1200, 1600, 2500]) {
      await page.setViewportSize({width: viewportWidth, height: 1000});
      await page.waitForFunction(() => {
        const layout = document.querySelector('.layout'), style = getComputedStyle(layout);
        const maximum = Math.floor(Math.min(420, layout.clientWidth - parseFloat(style.getPropertyValue('--lesson-min')) - parseFloat(style.getPropertyValue('--workbench-min'))));
        return Number(document.querySelector('#sidebar-resizer').getAttribute('aria-valuemax')) === maximum;
      });
      await handle.focus(); await page.keyboard.press('End');
      const limit = Number(await handle.getAttribute('aria-valuemax'));
      assert.equal(await width(), limit);
      const dimensions = await page.evaluate(() => {
        const layout = document.querySelector('.layout'), style = getComputedStyle(layout);
        return {maximum: Math.min(420, layout.clientWidth - parseFloat(style.getPropertyValue('--lesson-min')) - parseFloat(style.getPropertyValue('--workbench-min'))), lesson: document.querySelector('#lesson-panel').getBoundingClientRect().width, editor: document.querySelector('#workbench').getBoundingClientRect().width, lessonMin: parseFloat(style.getPropertyValue('--lesson-min')), editorMin: parseFloat(style.getPropertyValue('--workbench-min'))};
      });
      assert.equal(limit, Math.floor(dimensions.maximum));
      assert.ok(dimensions.lesson >= dimensions.lessonMin && dimensions.editor >= dimensions.editorMin);
      await drag(-30); assert.equal(await width(), limit - 30);
      await noOverflow();
    }
  });
  await check('pointer cancellation, capture loss and window blur stop dragging', async () => {
    await handle.evaluate(element => element.addEventListener('pointerdown', event => { element.dataset.testPointer = event.pointerId; }));
    for (const action of ['pointercancel', 'capture-loss', 'blur']) {
      const box = await handle.boundingBox();
      await page.mouse.move(box.x + box.width / 2, box.y + 30); await page.mouse.down();
      assert.equal(await page.evaluate(() => document.body.classList.contains('resizing-sidebar')), true);
      await handle.evaluate((element, action) => {
        const pointerId = Number(element.dataset.testPointer);
        if (action === 'pointercancel') element.dispatchEvent(new PointerEvent('pointercancel', {pointerId}));
        else if (action === 'capture-loss') element.releasePointerCapture(pointerId);
        else window.dispatchEvent(new Event('blur'));
      }, action);
      await page.mouse.up();
      const stopped = await width(); await page.mouse.move(box.x + 80, box.y + 30);
      assert.equal(await width(), stopped);
      assert.equal(await page.evaluate(() => document.body.classList.contains('resizing-sidebar')), false);
    }
  });
  await check('mobile drawer stays unchanged and resizing it cancels an active desktop drag', async () => {
    const box = await handle.boundingBox();
    await page.mouse.move(box.x + box.width / 2, box.y + 30); await page.mouse.down();
    for (const viewportWidth of [800, 390]) {
      await page.setViewportSize({width: viewportWidth, height: 844});
      await page.waitForFunction(() => !document.body.classList.contains('resizing-sidebar') && document.querySelector('#sidebar').inert);
      assert.equal(await handle.isVisible(), false);
      assert.equal(await page.evaluate(() => document.body.classList.contains('resizing-sidebar')), false);
      await page.locator('#toggle-nav').click();
      assert.equal(await page.locator('#sidebar').evaluate(element => element.inert), false);
      await noOverflow();
      await page.keyboard.press('Escape');
      assert.equal(await page.locator('#sidebar').evaluate(element => element.inert), true);
    }
    await page.mouse.up();
    await page.setViewportSize({width: 1440, height: 1000});
    assert.equal(await handle.isVisible(), true);
    await page.reload();
    await page.waitForFunction(() => !document.querySelector('#editor').disabled);
    assert.equal(await width(), 250, 'Width is per-page, not persisted');
  });
  assert.deepEqual(report.errors, []); assert.deepEqual(report.externalRequests, []);
  report.scope = 'Real pointer/keyboard sidebar resizing, width bounds and existing responsive drawer; no example execution.';
  report.status = 'passed';
}

async function verifyHierarchy(page, course, ids) {
  const snapshot = structuredClone(course);
  const firstDomain = snapshot.domains[0];
  const [plain, queued, watched] = firstDomain.lessons;
  assert.ok(plain && queued && watched);
  // Only directory metadata is decorated; lazy lesson loading still reads real files.
  firstDomain.lessons = [plain, queued, watched];
  for (const [id, topic] of [[queued, '队列示范子主题'], [watched, '状态示范子主题']]) {
    snapshot.lessons[id].category = '层级示范类别'; snapshot.lessons[id].topic = topic;
  }
  snapshot.lessons[plain].category = '直接课节示范'; delete snapshot.lessons[plain].topic;
  await page.route('**/api/course?summary=1', route => route.fulfill({json: snapshot}));
  report.hierarchyLessons = {plain, queued, watched};
  for (const viewport of [{width: 1440, height: 1000}, {width: 390, height: 844}]) {
    await page.setViewportSize(viewport);
    await page.goto(new URL('#' + queued, base).href);
    await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, queued);
    await page.locator('#automatic').uncheck();
    await check(`${viewport.width}px direct link opens all four-level ancestors`, async () => {
      const state = await page.locator('.lesson-link[data-id="' + queued + '"]').evaluate(link => {
        const ancestors = [];
        for (let parent = link.parentElement; parent !== document.querySelector('#lesson-list'); parent = parent.parentElement) {
          if (parent.tagName === 'DETAILS') ancestors.push(parent.open);
        }
        return {ancestors, number: link.querySelector('.nav-number').textContent};
      });
      assert.deepEqual(state.ancestors, [true, true, true]);
      assert.match(state.number, /^01\.02\.01\.01$/);
      assert.equal(await page.locator('.lesson-link[data-id="' + plain + '"] .nav-number').textContent(), '01.01.01');
    });
    if (viewport.width < 950) await page.locator('#toggle-nav').click();
    await check(`${viewport.width}px topic search hides siblings and keyboard folds topic`, async () => {
      await page.locator('#search').fill('队列示范子主题');
      assert.equal(await page.locator('.lesson-link:visible').count(), 1);
      const topic = page.locator('.topic-group[data-topic="队列示范子主题"]');
      assert.equal(await topic.getAttribute('open'), '');
      assert.equal(await page.locator('.topic-group[data-topic="状态示范子主题"]').isVisible(), false);
      await topic.locator('summary').focus(); await page.keyboard.press('Enter');
      assert.equal(await topic.getAttribute('open'), null);
      await page.keyboard.press('Enter'); assert.equal(await topic.getAttribute('open'), '');
      await page.locator('#search').fill('');
      await open(page, plain);
      assert.equal(await page.locator('.lesson-link[data-id="' + plain + '"]').evaluate(link => link.parentElement.className), 'category-group');
    });
    await check(`${viewport.width}px previous next and code focus survive mixed levels`, async () => {
      await page.locator('#next').click();
      await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, queued);
      await page.locator('#next').click();
      await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, watched);
      await page.locator('#previous').click();
      await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, queued);
      await page.locator('#steps details').first().locator('[data-focus]').click();
      assert.equal(await page.locator('#gutter .focused').count() > 0, true);
      assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1));
    });
    await page.screenshot({path: path.join(artifacts, 'hierarchy-' + viewport.width + '.png'), fullPage: true});
  }
  assert.deepEqual(report.errors, []); assert.deepEqual(report.externalRequests, []);
  report.scope = 'Three/four-level fixture metadata in isolated real browser, real lazy lesson source; no course lesson content decorated or executed.';
  report.status = 'passed';
}

async function verifyLearningFlow(page, course, ids) {
  const previewId = ids.find(id => {
    const experiment = course.lessons[id].experiment;
    const replacement = (experiment?.from || '') + (experiment?.to || '');
    return experiment?.from && experiment.to && replacement.includes('\n') && /[<>&]/.test(replacement);
  });
  const deletionId = ids.find(id => id !== previewId && course.lessons[id].experiment?.from);
  assert.ok(previewId && deletionId, 'Two lessons with real experiments are required');
  const snapshot = structuredClone(course);
  snapshot.lessons[deletionId].experiment.to = '';
  await page.route('**/api/course*', route => route.fulfill({json: snapshot}));
  await page.goto(base);
  await open(page, previewId);
  await page.locator('#automatic').uncheck();
  await check('experiment shows the exact file and replacement before prediction', async () => {
    const experiment = snapshot.lessons[previewId].experiment;
    assert.equal(await page.locator('#experiment-file').count(), 1, 'Exact experiment file preview exists');
    assert.equal(await page.locator('#experiment-file').textContent(), experiment.file || snapshot.lessons[previewId].entry);
    assert.equal(await page.locator('#experiment-from').textContent(), experiment.from);
    assert.equal(await page.locator('#experiment-to').textContent(), experiment.to);
    assert.equal(await page.locator('#experiment-from > *, #experiment-to > *').count(), 0, 'Rust source is rendered as text, not HTML');
    assert.equal(await page.locator('#variant-expected').getAttribute('open'), null, 'Expected result stays folded before prediction');
  });
  await open(page, deletionId);
  await check('empty replacement is explained as deletion before prediction', async () => {
    assert.equal(await page.locator('#experiment-from').textContent(), snapshot.lessons[deletionId].experiment.from);
    assert.equal(await page.locator('#experiment-to').textContent(), '（删除，不插入代码）');
  });
  await page.setViewportSize({width: 390, height: 844});
  await check('390px experiment preview does not overflow the page', async () => {
    assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1));
  });
  await page.setViewportSize({width: 1440, height: 1000});
  await page.locator('#clear-progress').click();
  await open(page, ids[0]);
  await check('completion action sits immediately left of next lesson at both widths', async () => {
    for (const viewport of [{width: 1440, height: 1000}, {width: 390, height: 844}]) {
      await page.setViewportSize(viewport);
      assert.deepEqual(await page.locator('.forward-actions > button').evaluateAll(buttons => buttons.map(button => button.id)), ['mark-complete', 'next']);
      const mark = await page.locator('#mark-complete').boundingBox();
      const next = await page.locator('#next').boundingBox();
      assert.ok(mark && next && mark.x < next.x && Math.abs(mark.y - next.y) < 2);
      assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1));
    }
  });
  await page.setViewportSize({width: 1440, height: 1000});
  await check('mark learned action records the lesson and opens the next lesson', async () => {
    assert.equal(await page.locator('#mark-complete').textContent(), '标记已学并下一节');
    assert.equal(await page.locator('#mark-complete').getAttribute('aria-pressed'), null, 'Completion navigation is an action, not a toggle');
    await page.locator('#mark-complete').click();
    await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, ids[1]);
    const stored = await page.evaluate(() => JSON.parse(localStorage.getItem('rust-interactive.progress.v1') || '[]'));
    assert.ok(stored.includes(ids[0]));
  });
  await open(page, ids[0]);
  await check('clicking a learned lesson again keeps it learned and moves next', async () => {
    assert.equal(await page.locator('#mark-complete').textContent(), '已学 ✓ · 下一节');
    await page.locator('#mark-complete').click();
    await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, ids[1]);
    const stored = await page.evaluate(() => JSON.parse(localStorage.getItem('rust-interactive.progress.v1') || '[]'));
    assert.ok(stored.includes(ids[0]));
  });
  await open(page, ids.at(-1));
  await check('last lesson is marked learned without navigating away', async () => {
    assert.equal(await page.locator('#mark-complete').textContent(), '标记已学');
    await page.locator('#mark-complete').click();
    assert.equal(await page.locator('[aria-current="page"]').getAttribute('data-id'), ids.at(-1));
    assert.equal(await page.locator('#mark-complete').textContent(), '已学 ✓');
    assert.equal(await page.locator('#mark-complete').isDisabled(), true);
    const stored = await page.evaluate(() => JSON.parse(localStorage.getItem('rust-interactive.progress.v1') || '[]'));
    assert.ok(stored.includes(ids.at(-1)));
  });
  assert.deepEqual(report.errors, []); assert.deepEqual(report.externalRequests, []);
  report.lessons = ids.length;
  report.scope = 'Experiment change preview before prediction and one-click lesson completion navigation.';
  report.status = 'passed';
}

(async () => {
  fs.mkdirSync(artifacts, {recursive: true});
  const browser = await chromium.launch({
    executablePath: process.env.BROWSER_EXECUTABLE || '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome',
    args: ['--disable-breakpad', '--disable-crash-reporter'],
  });
  let page;
  try {
    const context = await browser.newContext({viewport: {width: 1440, height: 1000}, acceptDownloads: true});
    await context.route(/^https?:/, route => {
      if (new URL(route.request().url()).origin === new URL(base).origin) return route.continue();
      report.externalRequests.push(route.request().url());
      return route.abort();
    });
    page = await context.newPage();
    const cdp = await context.newCDPSession(page);
    async function editorListeners() {
      const {result} = await cdp.send('Runtime.evaluate', {expression: 'document.getElementById("editor")'});
      const {listeners} = await cdp.send('DOMDebugger.getEventListeners', {objectId: result.objectId});
      return listeners.map(listener => listener.type).sort();
    }
    page.on('pageerror', error => report.errors.push(error.message));
    page.on('console', message => { if (message.type() === 'warning') report.warnings.push(message.text()); });
    const response = await context.request.get(new URL('/api/course', base).href);
    assert.equal(response.status(), 200);
    const course = await response.json();
    const ids = course.domains.flatMap(domain => domain.lessons);
    if (hierarchyOnly) { await verifyHierarchy(page, course, ids); return; }
    if (sidebarResizeOnly) { await verifySidebarResize(page, course); return; }
    if (learningFlowOnly) { await verifyLearningFlow(page, course, ids); return; }
    if (directoryOnly) { await verifyDirectory(page, course, ids); return; }
    if (navigationOnly) { await verifyNavigation(page, context, course, ids, editorListeners); return; }
    if (testControlsOnly || expectationsOnly) { await verifyTestControls(page, context, course, expectationsOnly); return; }
    if (projectsOnly) { await verifyProjects(page, context, course, ids); return; }
    if (draftsOnly) { await verifyDrafts(page, context, course); return; }
    if (commandsOnly) { await verifyCommands(page, context, course, ids); return; }
    assert.ok(ids.length >= 2, 'At least two real pilot lessons required');
    const first = ids.find(id => course.lessons[id].profile === 'std');
    const multi = ids.find(id => Object.keys(course.lessons[id].source_files).some(file => file.startsWith('tests/')));
    assert.ok(first && multi, 'Requires standard and multi-file Cargo pilot');
    await page.goto(base);
    await open(page, first);
    await idle(page);
    await page.locator('#automatic').uncheck();
    const initialListeners = await editorListeners();
    await check('three-column navigation and keyboard explanation folding', async () => {
      assert.equal(await page.locator('.domain-group').count(), course.domains.length);
      const editorBox = await page.locator('#editor').boundingBox();
      const runBox = await page.locator('#run').boundingBox();
      assert.ok(editorBox.y > 0 && editorBox.y + editorBox.height < 1000 && runBox.y + runBox.height < 1000, 'Code and run action are visible on the first desktop screen');
      assert.equal(await page.locator('#steps details[open]').count(), 1);
      const step = page.locator('#steps details').nth(1);
      await step.locator('summary').focus();
      await page.keyboard.press('Enter');
      assert.equal(await step.getAttribute('open'), '');
      await page.keyboard.press('Enter');
      assert.equal(await step.getAttribute('open'), null);
    });
    await check('step/code two-way navigation selects actual source line', async () => {
      const target = course.lessons[first].steps[1].focus;
      await page.locator('#steps details').nth(1).locator('summary').click();
      await page.locator('#steps details').nth(1).locator('[data-focus]').click();
      const selection = await page.locator('#editor').evaluate(e => e.value.slice(e.selectionStart, e.selectionEnd));
      assert.ok(selection.includes(target.needle));
      const number = await page.locator('#gutter .focused').getAttribute('data-line');
      await page.locator('#gutter [data-line="' + number + '"]').click();
      assert.equal(await page.locator('#steps details').nth(1).getAttribute('open'), '');
      assert.ok((await page.locator('#step-position').innerText()).includes(number));
    });
    await check('original source runs with real expected stdout', async () => {
      await page.locator('#restore').click();
      await run(page);
      assert.equal(await page.locator('#output').textContent(), course.lessons[first].expected);
      assert.ok((await page.locator('#run-status').innerText()).includes('完成'));
    });
    await check('experiment prediction and real variant execution', async () => {
      const experiment = course.lessons[first].experiment;
      await page.locator('#prediction').fill('先预测，再运行验证');
      await page.locator('#apply-variant').click();
      assert.ok((await page.locator('#editor').inputValue()).includes(experiment.to));
      await run(page);
      if (experiment.expect.stdout !== undefined) assert.equal(await page.locator('#output').textContent(), experiment.expect.stdout);
      assert.equal(await page.locator('#variant-expected').getAttribute('open'), null);
    });
    await check('keyboard edit, Rust diagnostics, and error line focus', async () => {
      await source(page, 'fn main() {\n    let value: i32 = "wrong";\n    println!("{value}");\n}\n');
      await run(page, 'check');
      assert.ok((await page.locator('#syntax-status').innerText()).includes('失败'));
      assert.ok(await page.locator('#diagnostic-list button').count());
      await page.locator('#diagnostic-list button').first().click();
      assert.ok((await page.locator('#editor').evaluate(e => e.value.slice(e.selectionStart, e.selectionEnd))).includes('wrong'));
      assert.ok(await page.locator('#gutter .error').count());
    });
    await check('stdin and JSON arguments arrive at real Rust process', async () => {
      await source(page, 'use std::io::{self, Read};\nfn main() {\n let mut s = String::new();\n io::stdin().read_to_string(&mut s).unwrap();\n println!("{}|{}", s.trim(), std::env::args().nth(1).unwrap());\n}\n');
      await page.locator('#input-detail summary').click();
      await page.locator('#input').fill('from stdin\n');
      await page.locator('#args').fill('["one argument"]');
      await run(page);
      assert.equal(await page.locator('#output').textContent(), 'from stdin|one argument\n');
    });
    await check('cancel and discard an obsolete execution on edit', async () => {
      await source(page, 'fn main() { loop { std::thread::yield_now(); } }');
      await page.locator('#run').click();
      await page.waitForFunction(() => !document.querySelector('#cancel').hidden);
      await page.locator('#cancel').click();
      await idle(page);
      assert.ok((await page.locator('#run-status').innerText()).includes('停止'));
      await page.locator('#run').click();
      await page.waitForFunction(() => !document.querySelector('#cancel').hidden);
      await source(page, 'fn main() { println!("current source"); }');
      await idle(page);
      await run(page);
      assert.equal(await page.locator('#output').textContent(), 'current source\n');
    });
    await check('automatic check debounces edits and clears old diagnostics', async () => {
      await page.locator('#automatic').check();
      await source(page, 'fn main() { let x: i32 = "bad"; }');
      await page.waitForFunction(() => document.querySelector('#syntax-status').textContent.includes('失败'), null, {timeout: 90000});
      await source(page, 'fn main() {}');
      await page.waitForFunction(() => document.querySelector('#syntax-status').textContent.includes('通过'), null, {timeout: 90000});
      assert.equal(await page.locator('#diagnostic-list button').count(), 0);
      await page.locator('#automatic').uncheck();
    });
    await check('search filters hierarchical lesson navigation', async () => {
      await page.locator('#search').fill(course.lessons[multi].title);
      assert.equal(await page.locator('#lesson-list a.lesson-link:visible').count(), 1);
      await page.locator('#search').fill('');
    });
    await check('all navigation IDs, clean lesson state, and no listener growth', async () => {
      for (const id of ids) {
        await open(page, id);
        assert.equal(await page.locator('#steps details[open]').count(), 1);
        // A visited lesson now restores its draft. Explicit restore establishes
        // the original-source baseline for this separate whole-course check.
        await page.locator('#restore').click();
        assert.equal(await page.locator('#editor').inputValue(), course.lessons[id].source_files[course.lessons[id].entry]);
        assert.equal(await page.locator('#editor').count(), 1);
      }
      assert.deepEqual(await editorListeners(), initialListeners);
      report.editorListeners = initialListeners;
    });
    await check('previous and next lesson actions follow course order', async () => {
      await open(page, ids[0]);
      assert.equal(await page.locator('#previous').isDisabled(), true);
      await page.locator('#next').click();
      await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, ids[1]);
      await page.locator('#previous').click();
      await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id, ids[0]);
      assert.equal(await page.locator('#steps details[open]').count(), 1);
    });
    await open(page, multi);
    await check('multi-file edit persists across tabs and runs Cargo tests', async () => {
      const testFile = Object.keys(course.lessons[multi].source_files).find(file => file.startsWith('tests/'));
      assert.ok(testFile, 'Pilot has integration test file');
      await page.locator('#file-tabs [data-file="' + testFile + '"]').click();
      await page.locator('#editor').focus();
      await page.keyboard.press('ControlOrMeta+End');
      await page.keyboard.insertText('\n#[test]\nfn browser_edited_test() { assert_eq!(2 + 2, 4); }\n');
      await page.locator('#file-tabs [data-file="' + course.lessons[multi].entry + '"]').click();
      await page.locator('#file-tabs [data-file="' + testFile + '"]').click();
      assert.ok((await page.locator('#editor').inputValue()).includes('browser_edited_test'));
      await run(page, 'test');
      assert.match(await page.locator('#output').textContent(), /running [1-9]\d* tests?/);
      const valid = await page.locator('#editor').inputValue();
      await source(page, valid.replace('2 + 2, 4', '2 + 2, 5'));
      await run(page, 'test');
      assert.ok((await page.locator('#run-status').textContent()).includes('失败'));
      assert.ok((await page.locator('#output').textContent()).includes('browser_edited_test'));
      await source(page, valid);
      await run(page, 'test');
      assert.ok((await page.locator('#run-status').textContent()).includes('完成'));
    });
    await check('complete edited project exports as ZIP', async () => {
      const downloadPromise = page.waitForEvent('download');
      await page.locator('#export').click();
      const download = await downloadPromise;
      const saved = path.join(artifacts, 'edited-project.zip');
      await download.saveAs(saved);
      assert.equal(fs.readFileSync(saved).subarray(0, 2).toString(), 'PK');
      const extracted = spawnSync('python3', ['-c', 'import json,sys,zipfile; z=zipfile.ZipFile(sys.argv[1]); print(json.dumps({n:z.read(n).decode("utf-8", errors="replace") for n in z.namelist() if not n.endswith("/")}))', saved], {encoding: 'utf8'});
      assert.equal(extracted.status, 0, extracted.stderr);
      const exported = JSON.parse(extracted.stdout);
      for (const file of Object.keys(course.lessons[multi].source_files)) {
        assert.ok(Object.keys(exported).some(name => name === file || name.endsWith('/' + file)), 'Export contains ' + file);
      }
      assert.ok(Object.keys(exported).some(name => name.endsWith('Cargo.lock')));
      assert.ok(Object.values(exported).some(source => source.includes('browser_edited_test')));
      report.export = saved;
    });
    await check('quiz and durable learning progress', async () => {
      await page.locator('#quiz-options button').nth(course.lessons[multi].quiz.answer).click();
      assert.ok((await page.locator('#quiz-feedback').innerText()).includes('正确'));
      await page.locator('#mark-complete').click();
      assert.ok((await page.locator('#progress-text').innerText()).includes('1 /'));
      await page.reload();
      await open(page, multi);
      assert.ok((await page.locator('#progress-text').innerText()).includes('1 /'));
    });
    await page.screenshot({path: path.join(artifacts, 'desktop.png'), fullPage: true});
    await check('390px layout, code/lesson jumps, and navigation drawer', async () => {
      await page.setViewportSize({width: 390, height: 844});
      await page.locator('#show-editor').click();
      await page.waitForFunction(() => document.querySelector('#workbench').getBoundingClientRect().top < 100);
      await page.locator('#show-lesson').click();
      await page.locator('#toggle-nav').click();
      assert.equal(await page.locator('#toggle-nav').getAttribute('aria-expanded'), 'true');
      await page.screenshot({path: path.join(artifacts, 'mobile-navigation.png')});
      await page.locator('#close-nav').click();
      assert.equal(await page.locator('#toggle-nav').getAttribute('aria-expanded'), 'false');
      await page.waitForFunction(() => document.querySelector('#sidebar').getBoundingClientRect().right <= 0);
      assert.equal(await page.locator('#sidebar').evaluate(e => e.inert), true, 'Closed mobile drawer is removed from keyboard focus');
      assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1), 'No horizontal page overflow');
      await page.screenshot({path: path.join(artifacts, 'mobile.png'), fullPage: true});
    });
    assert.deepEqual(report.errors, []);
    assert.deepEqual(report.externalRequests, []);
    report.lessonsVisited = ids.length;
    report.status = 'passed';
  } catch (error) {
    report.status = 'failed';
    report.failure = error.stack;
    if (page) await page.screenshot({path: path.join(artifacts, 'failure.png'), fullPage: true}).catch(() => {});
    process.exitCode = 1;
  } finally {
    await browser.close();
    const name = hierarchyOnly ? 'browser-hierarchy-report.json' : sidebarResizeOnly ? 'browser-sidebar-resize-report.json' : learningFlowOnly ? 'browser-learning-flow-report.json' : directoryOnly ? 'browser-directory-report.json' : navigationOnly ? 'browser-navigation-report.json' : testControlsOnly ? 'browser-test-controls-report.json' : expectationsOnly ? 'browser-expectations-report.json' : projectsOnly ? 'browser-projects-report.json' : draftsOnly ? 'browser-drafts-report.json' : commandsOnly ? 'browser-commands-report.json' : 'browser-report.json';
    fs.writeFileSync(path.join(artifacts, name), JSON.stringify(report, null, 2));
    console.log(JSON.stringify(report, null, 2));
  }
})();
