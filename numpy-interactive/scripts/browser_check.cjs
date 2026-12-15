const assert = require('node:assert/strict');
const {chromium} = require(process.env.PLAYWRIGHT_MODULE || 'playwright');
const base = new URL(process.env.NUMPY_TUTORIAL_URL || 'http://127.0.0.1:8767/');

async function open(page, id) {
  await page.evaluate(target => { location.hash = target; }, id);
  await page.waitForFunction(target => document.querySelector('[aria-current="page"]')?.hash === '#' + target, id);
}

async function status(page, id, expected) {
  await page.waitForFunction(([id, expected]) => document.getElementById(id)?.textContent.includes(expected),
    [id, expected]);
}

async function verifyExamples(page) {
  return page.evaluate(async () => {
    const {PythonRuntime} = await import('./runtime.js');
    const runner = new PythonRuntime();
    const get = async (url, type) => {
      const response = await fetch(url);
      if (!response.ok) throw new Error(url + ' · ' + response.status);
      return response[type]();
    };
    const identical = (actual, wanted, id) => {
      if (actual !== wanted) throw new Error(id + ' · 实际 ' + JSON.stringify(actual) + ' / 预期 ' + JSON.stringify(wanted));
    };
    let examples = 0;
    let experiments = 0;
    let cases = 0;
    let expectedErrors = 0;
    let runtimeLimitations = 0;
    try {
      const pinned = await get('vendor/runtime.json', 'json');
      const {version} = await runner.start();
      identical(version, `Python ${pinned.python} · NumPy ${pinned.numpy}`, '运行环境');
      const manifest = await get('content/course.json', 'json');
      for (const directory of manifest.chapters) {
        const folder = 'content/' + directory;
        const chapter = await get(folder + '/chapter.json', 'json');
        for (const lesson of chapter.lessons) {
          const prefix = folder + '/examples/' + lesson.id;
          const code = await get(prefix + '.py', 'text');
          const expected = await get(prefix + '.out', 'text');
          const input = lesson.challenge?.cases[0].input ?? '';
          const result = await runner.request('run', code, input);
          identical(result.diagnostic, null, lesson.id + ' 原例诊断 ' + JSON.stringify(result.diagnostic));
          identical(result.stderr, '', lesson.id + ' 原例警告');
          identical(result.output, expected, lesson.id + ' 原例输出');
          examples++;
          const experiment = lesson.experiment;
          const edited = code.replace(experiment.from, () => experiment.to);
          const changed = await runner.request('run', edited, input);
          if (experiment.browserError) {
            identical(changed.diagnostic?.type, experiment.browserError, lesson.id + ' 已确认的网页运行限制');
            if (!changed.diagnostic?.message.includes(experiment.browserErrorMessage)) {
              throw new Error(lesson.id + ' 网页诊断与记录不一致');
            }
            runtimeLimitations++;
          } else if (experiment.error) {
            identical(changed.diagnostic?.type, experiment.error, lesson.id + ' 预期异常');
            expectedErrors++;
          } else {
            identical(changed.diagnostic, null, lesson.id + ' 修改后诊断 ' + JSON.stringify(changed.diagnostic));
            identical(changed.stderr, '', lesson.id + ' 修改后警告');
            if (changed.output === expected) throw new Error(lesson.id + ' 修改后输出无变化');
          }
          experiments++;
          for (const sample of lesson.challenge?.cases || []) {
            const actual = await runner.request('run', code, sample.input);
            identical(actual.diagnostic, null, lesson.id + ' 练习诊断 ' + JSON.stringify(actual.diagnostic));
            identical(actual.stderr, '', lesson.id + ' 练习警告');
            identical(actual.output, sample.output, lesson.id + ' 练习用例 ' + sample.name);
            cases++;
          }
        }
      }
      const reader = await runner.request('run', `import numpy as np
a = np.array([[0., 0.], [2., 6.], [4., 12.]])
b = np.array([1., 2., 5.])
x, residuals, rank, _ = np.linalg.lstsq(a, b, rcond=None)
print(int(rank), residuals.size)
print(np.allclose(x, [0.12, 0.36], rtol=0, atol=1e-12))
print(np.isclose(np.sum((a @ x - b)**2), 1.2))
print(np.allclose(np.cov(a, rowvar=False, ddof=1), [[4, 12], [12, 36]]))
`, '');
      identical(reader.diagnostic, null, '独立试读变体诊断');
      identical(reader.stderr, '', '独立试读变体警告');
      identical(reader.output, '1 0\nTrue\nTrue\nTrue\n', '独立试读变体结果');
      return {version, chapters: manifest.chapters.length, examples, experiments, expectedErrors, runtimeLimitations, cases, readerVariant: 'passed'};
    } finally { runner.cancel(); }
  });
}

(async () => {
  const browser = await chromium.launch(process.env.BROWSER_EXECUTABLE ? {
    executablePath: process.env.BROWSER_EXECUTABLE,
    args: ['--disable-breakpad', '--disable-crash-reporter', '--single-process', '--no-zygote'],
  } : {});
  try {
    const context = await browser.newContext({viewport: {width: 1440, height: 950}});
    const externalRequests = [];
    await context.route(/^https?:/, route => {
      if (new URL(route.request().url()).origin === base.origin) return route.continue();
      externalRequests.push(route.request().url());
      return route.abort();
    });
    const page = await context.newPage();
    const errors = [];
    page.on('pageerror', error => errors.push(error.message));
    page.setDefaultTimeout(12000);
    await page.goto(base.href);
    await status(page, 'lesson-title', '第一个 NumPy 数组');
    const pinned = await context.request.get(new URL('vendor/runtime.json', base).href);
    assert.ok(pinned.ok());
    await status(page, 'runtime-status', 'NumPy ' + (await pinned.json()).numpy);
    assert.equal(await page.locator('#automatic').isChecked(), true);

    await page.locator('#steps button').nth(1).click();
    assert.equal(await page.locator('#step-position').textContent(), '2 / 2');
    assert.equal(await page.locator('#gutter .focused').count(), 1);
    await page.locator('#run').click();
    await status(page, 'run-status', '运行完成');
    assert.match(await page.locator('#output').textContent(), /ndarray\n\[12 15 13\]/);

    await page.locator('#apply-variant').click();
    assert.match(await page.locator('#editor').inputValue(), /12, 18, 13/);
    await page.locator('#run').click();
    await status(page, 'run-status', '运行完成');
    assert.match(await page.locator('#output').textContent(), /\[12 18 13\]/);

    await page.locator('#editor').fill('print(\n');
    await status(page, 'syntax-status', 'SyntaxError');
    assert.equal(await page.locator('#gutter .error').count(), 1);
    await page.locator('#syntax-line').click();
    assert.equal(await page.locator('#editor').evaluate(e => e.selectionStart), 0);
    await page.locator('#restore').click();
    await status(page, 'syntax-status', '语法检查通过');
    await page.locator('#undo-restore').click();
    assert.equal(await page.locator('#editor').inputValue(), 'print(\n');
    await page.locator('#restore').click();
    await status(page, 'syntax-status', '语法检查通过');
    await page.locator('#quiz-options button').first().click();
    await status(page, 'quiz-feedback', '答对了');
    await page.locator('#complete').click();
    await status(page, 'lesson-title', '形状、维数和元素数');
    await page.reload();
    await status(page, 'lesson-title', '形状、维数和元素数');
    assert.match(await page.locator('#progress-label').textContent(), /^1 \/ /);
    await open(page, 'array-first');
    await status(page, 'quiz-feedback', '答对了');
    await page.locator('#automatic').uncheck();
    await page.locator('#editor').fill('print(\n');
    await status(page, 'syntax-status', '可手动检查语法');
    await page.locator('#check').click();
    await status(page, 'syntax-status', 'SyntaxError');
    await open(page, 'shape');
    await open(page, 'array-first');
    assert.equal(await page.locator('#editor').inputValue(), 'print(\n');
    await page.locator('#restore').click();
    await page.locator('#automatic').check();

    await open(page, 'two-axis-index');
    await page.locator('#run').click();
    await status(page, 'run-status', '运行完成');
    assert.equal(await page.locator('#output').textContent(), '16\n(2,) [15, 14]\n');
    await page.locator('#apply-variant').click();
    await page.locator('#run').click();
    await status(page, 'run-status', '运行完成');
    assert.equal(await page.locator('#output').textContent(), '16\n(2, 1) [[15], [14]]\n');

    await open(page, 'broadcast-mismatch');
    await page.locator('#apply-variant').click();
    await status(page, 'syntax-status', '语法检查通过');
    await page.locator('#run').click();
    await status(page, 'runtime-error', 'ValueError');
    assert.match(await page.locator('#output').textContent(), /\(2, 3\) \(3, 1\)/);
    await page.locator('#restore').click();

    await open(page, 'lstsq-residual-info');
    await page.locator('#steps button').nth(1).click();
    assert.equal(await page.locator('#step-position').textContent(), '2 / 2');
    await page.locator('#run').click();
    await status(page, 'run-status', '运行完成');
    assert.equal(await page.locator('#output').textContent(), '1\n[]\n2.0\n');
    await page.locator('#apply-variant').click();
    await page.locator('#run').click();
    await status(page, 'run-status', '运行完成');
    assert.equal(await page.locator('#output').textContent(), '2\n[0.0]\n0.0\n');
    await page.locator('#restore').click();

    await open(page, 'practice-quality');
    await page.locator('#run-cases').click();
    await status(page, 'output', '通过 3 / 3');
    await page.locator('#load-starter').click();
    await page.locator('#run-cases').click();
    await status(page, 'output', '通过 0 / 3');
    await page.locator('#undo-restore').click();
    await page.locator('#run-cases').click();
    await status(page, 'output', '通过 3 / 3');

    await open(page, 'array-first');
    await page.locator('#editor').fill('while True:\n    pass\n');
    await page.locator('#run').click();
    await page.locator('#cancel').click();
    await status(page, 'run-status', '已停止');
    await page.locator('#restore').click();
    await page.locator('#run').click();
    await status(page, 'run-status', '运行完成');

    const totals = await verifyExamples(page);
    await page.setViewportSize({width:390,height:844});
    await page.locator('#menu').click();
    assert.equal(await page.locator('#sidebar').isVisible(), true);
    await page.locator('#outline a[href="#shape"]').click();
    await status(page, 'lesson-title', '形状、维数和元素数');
    assert.equal(await page.locator('#sidebar').isVisible(), false);
    assert.equal(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth), true);
    await page.locator('#show-editor').click();
    assert.equal(await page.locator('#show-lesson').isVisible(), true);
    await page.locator('#show-lesson').click();
    assert.equal(new URL(page.url()).hash, '#shape');
    assert.deepEqual(externalRequests, []);
    assert.deepEqual(errors, []);
    console.log(JSON.stringify({...totals, browserInteraction: 'passed', externalRequests: 0}));
    if (process.env.NUMPY_TUTORIAL_SCREENSHOT) {
      await page.setViewportSize({width:1440,height:950});
      await open(page, 'array-first');
      await page.screenshot({path: process.env.NUMPY_TUTORIAL_SCREENSHOT, fullPage:true});
    }
  } finally { await browser.close(); }
})().catch(error => { console.error(error); process.exitCode = 1; });
