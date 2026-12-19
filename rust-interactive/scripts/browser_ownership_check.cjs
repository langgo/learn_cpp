// 所有权章验收：真实课件与本机运行，延迟/失败注入只用于检查加载竞态。
const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const {spawnSync} = require('node:child_process');
const {createHash} = require('node:crypto');
const {chromium} = require(process.env.PLAYWRIGHT_MODULE || 'playwright');
const root = path.resolve(__dirname, '..');
const artifacts = path.resolve(process.env.RUST_UI_ARTIFACTS || path.join(root, '../.agents/rust-optimization/batch-01/reports/ui'));
const base = process.env.RUST_TUTORIAL_URL || 'http://127.0.0.1:8770/';
const report = {checks: [], errors: [], warnings: [], requests: [], timings: []};
report.sourceSha256 = Object.fromEntries(['app.js', 'editor.js', 'scripts/course.py', 'scripts/serve.py', 'content/course.json', 'content/03-ownership/outline.json'].map(file => [file, createHash('sha256').update(fs.readFileSync(path.join(root, file))).digest('hex')]));
const check = async (name, operation) => { await operation(); report.checks.push(name); };

(async () => {
  fs.mkdirSync(artifacts, {recursive: true});
  const browser = await chromium.launch({executablePath: process.env.BROWSER_EXECUTABLE || '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'});
  try {
    const context = await browser.newContext({viewport: {width: 1440, height: 1000}, acceptDownloads: true});
    const page = await context.newPage();
    page.on('pageerror', error => report.errors.push(error.message));
    page.on('console', message => { if (message.type() === 'warning') report.warnings.push(message.text()); });
    page.on('request', request => { if (new URL(request.url()).pathname.startsWith('/api/')) report.requests.push(request.url()); });
    const summary = await (await context.request.get(new URL('/api/course?summary=1', base).href)).json();
    const ids = summary.domains.find(domain => domain.id === '03-ownership').lessons;
    const allIds = summary.domains.flatMap(domain => domain.lessons);
    const originals = {};
    for (const id of ids) originals[id] = await (await context.request.get(new URL('/api/lesson/' + id, base).href)).json();
    const selected = async id => {
      await page.waitForFunction(id => document.querySelector('[aria-current="page"]')?.dataset.id === id && !document.querySelector('#editor').disabled, id);
    };
    const open = async id => {
      await page.evaluate(id => { location.hash = id; }, id);
      await selected(id);
    };
    const idle = async () => page.waitForFunction(() => document.querySelector('#cancel').hidden);
    const run = async () => {
      const response = page.waitForResponse(response => new URL(response.url()).pathname === '/api/run');
      await page.locator('#run').click();
      const result = await (await response).json(); await idle(); return result;
    };

    await check('live server delivers current frontend with cache revalidation', async () => {
      const response = await context.request.get(new URL('app.js', base).href);
      assert.equal(createHash('sha256').update(await response.body()).digest('hex'), report.sourceSha256['app.js']);
      assert.equal(response.headers()['cache-control'], 'no-cache');
    });
    await check('direct ownership-023 opens through directory and one lesson, not full course', async () => {
      const started = performance.now();
      await page.goto(new URL('#ownership-023', base).href); await selected('ownership-023');
      report.timings.push({id: 'ownership-023', ready: performance.now() - started});
      await page.locator('#automatic').uncheck(); await idle();
      assert.ok(report.requests.some(url => url.endsWith('/api/course?summary=1')));
      assert.deepEqual(report.requests.filter(url => url.includes('/api/lesson/')).map(url => new URL(url).pathname), ['/api/lesson/ownership-023']);
      assert.ok(!report.requests.some(url => new URL(url).pathname === '/api/course' && !new URL(url).search));
      assert.equal(await page.locator('#editor').inputValue(), originals['ownership-023'].source_files['main.rs']);
    });
    await check('all directory IDs preserve formal order; ownership has six contiguous categories', async () => {
      assert.deepEqual(await page.locator('.lesson-link').evaluateAll(links => links.map(link => link.dataset.id)), allIds);
      const groups = page.locator('.domain-group[data-domain="03-ownership"] .category-group');
      const categories = await groups.evaluateAll(items => items.map(item => item.dataset.category));
      assert.equal(categories.length, 6); assert.equal(new Set(categories).size, 6);
      assert.ok((await groups.locator('summary').allTextContents()).every(text => !text.includes('续段')));
      const numbers = await page.locator('.lesson-link .nav-number').allTextContents();
      assert.equal(numbers.length, new Set(numbers).size);
    });
    await check('keyboard folding and bidirectional code positioning', async () => {
      const step = page.locator('#steps details').nth(1);
      await step.locator('summary').focus(); await page.keyboard.press('Enter'); assert.equal(await step.getAttribute('open'), '');
      await step.locator('[data-focus]').click();
      const needle = originals['ownership-023'].steps[1].focus.needle;
      assert.ok((await page.locator('#editor').evaluate(editor => editor.value.slice(editor.selectionStart, editor.selectionEnd))).includes(needle));
      const number = await page.locator('#gutter .focused').getAttribute('data-line');
      await page.locator('#gutter [data-line="' + number + '"]').click();
      assert.ok((await page.locator('#step-position').textContent()).includes('第 ' + number + ' 行'));
    });
    await check('real original and experiment report stdout or precise compiler error', async () => {
      await page.locator('#restore').click();
      const original = await run(); assert.equal(original.exit_code, 0); assert.equal(original.stdout, originals['ownership-023'].expected);
      await page.locator('#prediction').fill('先判断两种引用的使用区间是否重叠');
      await page.locator('#apply-variant').click();
      const changed = await run(); assert.equal(changed.exit_code, 1);
      assert.ok(changed.diagnostics.some(item => item.code === 'E0502'));
      assert.ok(await page.locator('#diagnostic-list button').count());
      await page.locator('#diagnostic-list button').first().click(); assert.ok(await page.locator('#gutter .error').count());
      assert.equal(await page.locator('#variant-expected').getAttribute('open'), null);
      await page.locator('#restore').click();
    });
    await check('keyboard source edits, draft round trip, restore and export independent Cargo project', async () => {
      await page.locator('#editor').focus(); await page.keyboard.press('ControlOrMeta+End'); await page.keyboard.insertText('\n// 第一批浏览器草稿\n');
      const draft = await page.locator('#editor').inputValue();
      await open('ownership-024'); await open('ownership-023'); assert.equal(await page.locator('#editor').inputValue(), draft);
      const download = page.waitForEvent('download'); await page.locator('#export').click();
      const archive = path.join(artifacts, 'ownership-023.zip'); await (await download).saveAs(archive);
      const unpack = spawnSync('python3', ['-B', '-c', 'import sys,zipfile; zipfile.ZipFile(sys.argv[1]).extractall(sys.argv[2])', archive, path.join(artifacts, 'export')], {encoding: 'utf8'});
      assert.equal(unpack.status, 0, unpack.stderr);
      const guide = fs.readFileSync(path.join(artifacts, 'export/RUNNING.md'), 'utf8'); assert.ok(guide.includes('cargo'));
      const exportedSource = fs.readFileSync(path.join(artifacts, 'export/src/main.rs'), 'utf8'); assert.equal(exportedSource, draft);
      const built = spawnSync('cargo', ['run', '--offline', '--locked', '--quiet'], {cwd: path.join(artifacts, 'export'), env: {...process.env, CARGO_TARGET_DIR: path.join(artifacts, '../../build/export-target')}, encoding: 'utf8', timeout: 90000});
      assert.equal(built.status, 0, built.stderr); assert.equal(built.stdout, originals['ownership-023'].expected);
      report.export = {command: 'cargo run --offline --locked --quiet', stdout: built.stdout, stderr: built.stderr, exitCode: built.status};
      await page.locator('#restore').click(); assert.equal(await page.locator('#editor').inputValue(), originals['ownership-023'].source_files['main.rs']);
    });
    await check('delayed lesson cannot overwrite a newer selection and source controls are disabled while loading', async () => {
      let release, started;
      const wait = new Promise(resolve => { release = resolve; });
      const intercepted = new Promise(resolve => { started = resolve; });
      const pattern = '**/api/lesson/ownership-030';
      await page.route(pattern, async route => { const response = await route.fetch(); started(); await wait; await route.fulfill({response}); });
      await page.evaluate(() => { location.hash = 'ownership-030'; }); await intercepted;
      assert.equal(await page.locator('#editor').isDisabled(), true); assert.equal(await page.locator('#export').isDisabled(), true);
      await open('ownership-031'); release();
      await page.waitForResponse(response => new URL(response.url()).pathname === '/api/lesson/ownership-030');
      assert.equal(await page.locator('#lesson-title').textContent(), originals['ownership-031'].title);
      assert.equal(await page.locator('#editor').inputValue(), originals['ownership-031'].source_files['main.rs']);
      await page.unroute(pattern);
    });
    await check('failed single lesson can be retried without losing previous draft', async () => {
      const pattern = '**/api/lesson/ownership-026';
      await page.route(pattern, route => route.fulfill({status: 500, json: {error: '测试读取失败'}}));
      await page.evaluate(() => { location.hash = 'ownership-026'; });
      await page.waitForFunction(() => document.querySelector('#toast').textContent.includes('测试读取失败'));
      assert.equal(await page.locator('#editor').isDisabled(), false);
      await page.unroute(pattern); await open('ownership-031'); await open('ownership-026');
      assert.equal(await page.locator('#editor').inputValue(), originals['ownership-026'].source_files['main.rs']);
    });
    await check('every retained ownership lesson and every old ID can be visited without stale source', async () => {
      for (const id of ids) {
        await open(id);
        assert.equal(await page.locator('#lesson-title').textContent(), originals[id].title);
        assert.equal(await page.locator('#editor').inputValue(), originals[id].source_files[originals[id].entry]);
        const prerequisites = await page.locator('#prerequisites a').evaluateAll(links => links.map(link => link.hash.slice(1)));
        assert.deepEqual(prerequisites, originals[id].prerequisites);
      }
      await page.evaluate(() => localStorage.setItem('rust-interactive.draft.v1:ownership-076', JSON.stringify({drafts:[{source_signature:'old',files:{'main.rs':'// 旧课节草稿'}}]})));
      for (const [oldId, target] of Object.entries(summary.redirects)) {
        await page.evaluate(id => { location.hash = id; }, oldId); await selected(target);
        assert.equal(new URL(page.url()).hash, '#' + target);
      }
      assert.equal(await page.evaluate(() => JSON.parse(localStorage.getItem('rust-interactive.draft.v1:ownership-076')).drafts[0].files['main.rs']), '// 旧课节草稿');
      report.retainedVisited = ids.length; report.redirectsVisited = Object.keys(summary.redirects).length;
    });
    await check('390px direct foundations entry, multi-file editor and ownership navigation remain usable', async () => {
      await page.setViewportSize({width:390,height:844});
      const started = performance.now(); await page.goto(new URL('#foundations-002', base).href); await selected('foundations-002');
      report.timings.push({id: 'foundations-002', width:390, ready:performance.now()-started});
      await page.locator('#automatic').uncheck(); await idle();
      assert.equal(await page.locator('#file-tabs button').count(), 2);
      await page.locator('#show-editor').click(); assert.ok(await page.locator('#editor').isVisible());
      await page.locator('#file-tabs [data-file="Cargo.toml"]').click(); assert.match(await page.locator('#editor').inputValue(), /\[package\]/);
      await page.locator('#file-tabs [data-file="src/main.rs"]').click();
      const result = await run(); assert.equal(result.stdout, 'Cargo ready\n'); assert.equal(result.exit_code, 0);
      await page.locator('#toggle-nav').click(); await page.locator('#search').fill('ownership-023');
      await page.locator('.lesson-link[data-id="ownership-023"]').click(); await selected('ownership-023');
      assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth + 1));
      await page.screenshot({path:path.join(artifacts,'ownership-mobile.png'),fullPage:true});
      await page.setViewportSize({width:1440,height:1000});
      await page.screenshot({path:path.join(artifacts,'ownership-desktop.png'),fullPage:true});
    });
    assert.deepEqual(report.errors, []); assert.deepEqual(report.warnings, []);
    report.status = 'passed'; await context.close();
  } finally {
    await browser.close();
    fs.writeFileSync(path.join(artifacts,'ownership-browser.json'),JSON.stringify(report,null,2)+'\n');
  }
  console.log(JSON.stringify({status:report.status,checks:report.checks,timings:report.timings},null,2));
})().catch(error => { console.error(error); process.exitCode = 1; });
