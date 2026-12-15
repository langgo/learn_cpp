const assert = require('node:assert/strict');
const {parseArgs} = require('node:util');
const {chromium} = require(process.env.PLAYWRIGHT_MODULE || 'playwright');

const base = process.env.PYTORCH_TUTORIAL_URL || 'http://127.0.0.1:8768/';
const origin = new URL(base).origin;
const {values: options} = parseArgs({
  options: {
    all: {type: 'boolean'},
    lesson: {type: 'string', multiple: true},
    jobs: {type: 'string', default: '1'},
  },
});
assert.match(options.jobs, /^[12]$/, 'Use --jobs 1 or --jobs 2, within the local server limit');
const selected = new Set(options.lesson);

async function runExample(page, expected, error, label, errorMessage) {
  await page.locator('#run').click();
  const status = page.locator('#run-status');
  await page.waitForFunction(() => ['运行完成', '执行失败', '运行未完成'].includes(document.querySelector('#run-status').textContent));
  assert.equal(await status.textContent(), error ? '执行失败' : '运行完成', label);
  if (error) {
    const diagnostic = await page.locator('#runtime-error').textContent();
    assert.match(diagnostic, new RegExp(error), label);
    if (errorMessage) assert.ok(diagnostic.includes(errorMessage), `${label}: ${diagnostic}`);
  } else {
    assert.equal(await page.locator('#output').textContent(), expected, label);
  }
}

async function requestedLessons(page) {
  const fetchJSON = async path => (await page.request.get(new URL(path, base).href)).json();
  const {chapters} = await fetchJSON('content/course.json');
  const cases = [];
  for (const directory of chapters) {
    const {lessons} = await fetchJSON(`content/${directory}/chapter.json`);
    for (const lesson of lessons) {
      if (options.all || selected.has(lesson.id)) cases.push({directory, lesson});
    }
  }
  const lessonIDs = new Set(cases.map(({lesson}) => lesson.id));
  assert.ok([...selected].every(id => lessonIDs.has(id)), 'Unrecognized lesson ID');
  return cases;
}

async function checkLessonGroup(page, cases) {
  let challenges = 0;
  for (const {directory, lesson} of cases) {
    await page.goto(new URL(`#${lesson.id}`, base).href);
    await page.waitForFunction(title => document.querySelector('#lesson-title').textContent === title, lesson.title);
    await page.waitForFunction(focus => document.querySelector('#highlight .focused')?.textContent.includes(focus),
      lesson.steps[0].focus.split('\n')[0]);
    const expected = await page.request.get(new URL(`content/${directory}/examples/${lesson.id}.out`, base).href);
    assert.ok(expected.ok(), lesson.id);
    await runExample(page, await expected.text(), undefined, lesson.id);
    if (lesson.challenge) {
      const status = page.locator('#run-status');
      await page.locator('#load-starter').click();
      await page.locator('#run-cases').click();
      await page.waitForFunction(() => document.querySelector('#run-status').textContent === '验收未通过');
      await page.locator('#restore').click();
      await page.locator('#run-cases').click();
      await page.waitForFunction(() => ['验收通过', '验收未通过'].includes(document.querySelector('#run-status').textContent));
      assert.equal(await status.textContent(), '验收通过', lesson.id);
      challenges += lesson.challenge.cases.length;
    }
    if (selected.has(lesson.id)) {
      await page.locator('#apply-variant').click();
      const {output, error, errorMessage} = lesson.experiment;
      await runExample(page, output, error, `${lesson.id} experiment`, errorMessage);
    }
  }
  return challenges;
}

async function checkLessons(page, createPage) {
  const cases = await requestedLessons(page);
  const pages = [page];
  if (options.jobs === '2' && cases.length > 1) pages.push(await createPage());
  const groups = pages.map(() => []);
  cases.forEach((entry, index) => groups[index % pages.length].push(entry));
  const counts = await Promise.all(pages.map((worker, index) => checkLessonGroup(worker, groups[index])));
  const challenges = counts.reduce((sum, count) => sum + count, 0);
  console.log(`Browser: ${cases.length} reference runs, ${selected.size} selected experiments and ${challenges} challenge cases passed.`);
}

async function mobileNavigation(mobile) {
  const previous = mobile.viewportSize();
  await mobile.setViewportSize({width: 390, height: 844});
  try {
    await mobile.goto(base);
    await mobile.locator('#outline a[href="#tensor-shape"]').waitFor({state: 'attached'});
    await mobile.locator('#menu').click();
    assert.equal(await mobile.locator('#menu').getAttribute('aria-expanded'), 'true');
    await mobile.locator('#outline a[href="#tensor-shape"]').click();
    await mobile.waitForFunction(() => document.querySelector('#lesson-title').textContent === '用形状记录每个轴的长度');
    assert.equal(await mobile.locator('#menu').getAttribute('aria-expanded'), 'false');
    await mobile.locator('#show-editor').click();
    await mobile.waitForFunction(() => {
      const top = document.querySelector('#workbench').getBoundingClientRect().top;
      return top >= 0 && top < innerHeight / 2;
    });
  } finally {
    await mobile.setViewportSize(previous);
  }
}

async function check() {
  const channel = process.env.CHROME_CHANNEL;
  const executablePath = process.env.BROWSER_EXECUTABLE;
  const launchOptions = executablePath ? {
    executablePath,
    args: ['--disable-breakpad', '--disable-crash-reporter', '--single-process', '--no-zygote'],
  } : channel ? {channel} : {};
  const browsers = [];
  try {
    const errors = [];
    const offOrigin = [];
    async function createPage() {
      // Give each worker its own browser for single-process headless mode.
      const browser = await chromium.launch(launchOptions);
      browsers.push(browser);
      const page = await browser.newPage({viewport: {width: 1440, height: 940}});
      page.on('pageerror', error => errors.push(error.message));
      await page.route('**/*', route => {
        if (new URL(route.request().url()).origin === origin) return route.continue();
        offOrigin.push(route.request().url());
        return route.abort();
      });
      return page;
    }
    const page = await createPage();
    const text = (selector, expected) => page.waitForFunction(
      ([selector, expected]) => document.querySelector(selector).textContent.includes(expected),
      [selector, expected],
    );
    await page.goto(base);
    await text('#runtime-status', 'PyTorch 2.15.0');
    await text('#lesson-title', '从列表创建第一个张量');
    await text('#syntax-status', '语法检查通过');
    assert.equal(await page.locator('#automatic').isChecked(), true);
    assert.match(await page.title(), /PyTorch 互动教程$/);
    await page.getByRole('button', {name: /分别核对类型和值/}).click();
    await text('#highlight .focused', 'print(type(readings).__name__)');
    assert.ok(await page.locator('.t-keyword').count());
    await page.locator('#run').click();
    await text('#run-status', '运行完成');
    assert.equal(await page.locator('#output').textContent(), 'Tensor\ntensor([2, 4, 6])\n');
    await page.locator('#apply-variant').click();
    await page.locator('#run').click();
    await text('#output', 'tensor([2, 9, 6])');
    await page.locator('#quiz-options button').nth(1).click();
    await text('#quiz-feedback', '答对了');

    const editor = page.locator('#editor');
    await editor.fill('import torch\nprint(\n');
    await text('#syntax-status', 'SyntaxError');
    await text('#syntax-line', '第 2 行');
    assert.equal(await page.locator('#runtime-error').isHidden(), true);
    await editor.fill('import torch\nprint(torch.ones(2) + torch.ones(3))\n');
    await text('#syntax-status', '语法检查通过');
    await page.locator('#run').click();
    await text('#run-status', '执行失败');
    await text('#runtime-error', 'RuntimeError');

    await editor.fill('while True:\n    pass\n');
    const submitted = page.waitForRequest(request => request.url().endsWith('/api/run'));
    await page.locator('#run').click();
    await submitted;
    const cancel = page.waitForResponse(response => response.url().endsWith('/api/cancel'));
    await page.locator('#cancel').click();
    const canceled = await (await cancel).json();
    assert.equal(canceled.stopped, true);
    await text('#run-status', '已停止');
    await page.locator('#restore').click();
    assert.match(await editor.inputValue(), /torch\.tensor\(\[2, 4, 6\]\)/);
    await page.locator('#run').click();
    await text('#run-status', '运行完成');
    if (await page.locator('a[href="#tensor-shape"]').count()) {
      await editor.fill('import time\ntime.sleep(2)\nprint("OLD OUTPUT")\n');
      const submitted = page.waitForRequest(request => request.url().endsWith('/api/run'));
      await page.locator('#run').click();
      await submitted;
      await page.locator('#outline a[href="#tensor-shape"]').click();
      await text('#lesson-title', '用形状记录每个轴的长度');
      await text('#syntax-status', '语法检查通过');
      await page.locator('#run').click();
      await text('#run-status', '运行完成');
      assert.equal(await page.locator('#output').textContent(), '(2, 3)\n2 6\n');
      await page.goto(new URL('#tensor-first', base).href);
      await text('#lesson-title', '从列表创建第一个张量');
      assert.match(await editor.inputValue(), /OLD OUTPUT/);
      await page.locator('#restore').click();
    }
    assert.deepEqual(errors, []);
    assert.deepEqual(offOrigin, []);
    if (process.env.SCREENSHOT) await page.screenshot({path: process.env.SCREENSHOT});
    console.log('Browser pilot: focus, run, edit, quiz, syntax/runtime error, stop, restore and navigation passed.');
    if (await page.locator('a[href="#tensor-shape"]').count()) await mobileNavigation(page);
    if (options.all || selected.size) await checkLessons(page, createPage);
    assert.deepEqual(errors, []);
    assert.deepEqual(offOrigin, []);
  } finally {
    await Promise.all(browsers.map(browser => browser.close()));
  }
}

check().catch(error => { console.error(error); process.exitCode = 1; });
