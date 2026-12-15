const { chromium } = require(process.env.PLAYWRIGHT_MODULE || "playwright");
const assert = require("node:assert/strict");
const path = require("node:path");
const fs = require("node:fs");
const base = process.env.GO_TUTORIAL_URL || "http://127.0.0.1:8768";
const artifacts = path.join(__dirname, ".agents", "browser");
const executablePath = process.env.CHROMIUM_EXECUTABLE;
const waitText = (page, selector, value) => page.waitForFunction(([selector, value]) =>
  document.querySelector(selector).textContent === value, [selector, value], {timeout: 60000});
const setLesson = (page, id) => page.evaluate(id => { location.hash = id; }, id);

(async () => {
  fs.mkdirSync(artifacts, { recursive: true });
  const browser = await chromium.launch({ executablePath });
  const errors = [];
  const errorsOf = page => {
    page.on("pageerror", error => errors.push(error.message));
    page.on("console", msg => {
      if (["warning", "error"].includes(msg.type())) {
        const location = msg.location();
        errors.push(location.url ? `${msg.text()} (${location.url})` : msg.text());
      }
    });
    page.on("response", response => {
      if (response.status() >= 400) errors.push(`${response.status()} ${response.url()}`);
    });
  };
  try {
    const desktop = await browser.newPage({viewport: {width: 1440, height: 920}, acceptDownloads: true});
    errorsOf(desktop);
    const data = await fetch(base + "/api/course").then(response => response.json());
    const lessonCount = Object.keys(data.lessons).length;
    const nextID = data.themes[0].categories[0].lessons[1];
    await desktop.addInitScript(() => {
      if (!localStorage.getItem("go-interactive-course-v1")) {
        localStorage.setItem("go-interactive-course-v1", JSON.stringify({drafts: {hello: {source: "old draft"}}}));
      }
    });
    await desktop.goto(base + "/");
    await waitText(desktop, "#lesson-title", data.lessons.hello.title);
    await waitText(desktop, "#sidebar #progress-label", "已学 0 / " + lessonCount);
    assert.equal(await desktop.locator("#sidebar #progress").isVisible(), true);
    assert.equal(await desktop.locator("#editor").inputValue(), data.lessons.hello.source);
    assert.equal(await desktop.locator("#run").evaluate(el => el.getBoundingClientRect().bottom <= innerHeight), true);
    assert.deepEqual(await desktop.locator("#steps details").evaluateAll(items => items.map(el => el.open)), [true, false]);
    await desktop.locator("#steps .step").nth(1).locator("summary").focus();
    await desktop.keyboard.press("Space");
    assert.equal(await desktop.locator("#steps .step").nth(1).evaluate(el => el.open), true);
    await desktop.keyboard.press("Enter");
    assert.equal(await desktop.locator("#steps .step").nth(1).evaluate(el => el.open), false);
    await desktop.locator("#steps .step").first().locator("button").click();
    assert.match(await desktop.locator("#focus-label").innerText(), /第 5 行/);
    assert.equal(await desktop.locator("#editor").evaluate(el => el.value.slice(el.selectionStart, el.selectionEnd)), "func main() {");
    assert.equal(await desktop.locator("#highlight .current-line").innerText(), "func main() {");
    await desktop.locator('#gutter button[data-line="6"]').click();
    assert.equal(await desktop.locator("#steps .step").nth(1).evaluate(el => el.open), true);
    await desktop.locator("#run").click();
    await waitText(desktop, "#stdout", data.lessons.hello.expected);
    await desktop.screenshot({path: path.join(artifacts, "desktop.png")});
    await desktop.locator("#locate-experiment").click();
    await desktop.keyboard.insertText(data.lessons.hello.experiment.after);
    assert.equal(await desktop.locator("#steps .step").nth(1).evaluate(el => el.open), true);
    await waitText(desktop, "#run-status", "编译通过");
    await desktop.locator("#run").click();
    await waitText(desktop, "#stdout", data.lessons.hello.experiment.output);
    await desktop.locator("#answers button").nth(0).click();
    await waitText(desktop, "#feedback", "回答正确。");
    const downloadPromise = desktop.waitForEvent("download");
    await desktop.locator("#export").click();
    const download = await downloadPromise;
    await download.saveAs(path.join(artifacts, "download-main.go"));
    await desktop.locator("#next").click();
    await waitText(desktop, "#lesson-title", data.lessons[nextID].title);
    await waitText(desktop, "#sidebar #progress-label", "已学 1 / " + lessonCount);
    assert.equal(await desktop.locator("#sidebar #progress").evaluate(el => el.value), 1);
    assert.deepEqual(await desktop.locator("#steps details").evaluateAll(items => items.map(el => el.open)),
      data.lessons[nextID].steps.map((_, index) => index === 0));
    await setLesson(desktop, "hello");
    await waitText(desktop, "#lesson-title", data.lessons.hello.title);
    assert.ok((await desktop.locator("#editor").inputValue()).includes(data.lessons.hello.experiment.after));
    await desktop.locator("#reset").click();
    assert.equal(await desktop.locator("#editor").inputValue(), data.lessons.hello.source);
    await desktop.locator("#search").fill("goroutine");
    assert.equal(await desktop.locator("#catalog").getByText("用 channel 等到 goroutine 的结果").count(), 1);
    await desktop.locator("#search").clear();

    await setLesson(desktop, "pointers");
    await waitText(desktop, "#lesson-title", data.lessons.pointers.title);
    await desktop.locator("#apply-experiment").click();
    await waitText(desktop, "#run-status", "编译未通过");
    assert.ok((await desktop.locator("#stderr").innerText()).includes(data.lessons.pointers.experiment.diagnostic));
    await desktop.locator("#diagnostic-jump").click();
    assert.match(await desktop.locator("#focus-label").innerText(), /诊断位置/);
    await desktop.locator("#auto").uncheck();

    for (const id of ["input-fold", "endpoint"]) {
      await setLesson(desktop, id);
      await waitText(desktop, "#lesson-title", data.lessons[id].title);
      await desktop.locator("#grade").click();
      await desktop.waitForFunction(() => document.querySelector("#stdout").textContent.includes("未通过"));
      await desktop.locator("#reset").click();
      await desktop.locator("#grade").click();
      const length = data.lessons[id].challenge.cases.length;
      await waitText(desktop, "#run-status", length + " / " + length + " 通过");
    }
    await setLesson(desktop, "testing");
    await waitText(desktop, "#lesson-title", data.lessons.testing.title);
    await waitText(desktop, "#filename", "main_test.go");
    await desktop.locator("#run").click();
    await waitText(desktop, "#stdout", "PASS\n");
    await desktop.locator("#apply-experiment").click();
    await desktop.locator("#run").click();
    await desktop.waitForFunction(() => document.querySelector("#stdout").textContent.includes("got 500, want 501"));

    await setLesson(desktop, "hello");
    await waitText(desktop, "#lesson-title", data.lessons.hello.title);
    await desktop.route("**/api/execute", async route => {
      const response = await route.fetch();
      await new Promise(resolve => setTimeout(resolve, 650));
      await route.fulfill({response}).catch(() => {});
    });
    await desktop.locator("#run").click();
    await setLesson(desktop, "variables");
    await waitText(desktop, "#lesson-title", data.lessons.variables.title);
    await desktop.waitForTimeout(850);
    await waitText(desktop, "#run-status", "尚未运行");
    await desktop.unroute("**/api/execute");
    await desktop.evaluate(() => window.originalCourseEditor = document.querySelector("#editor"));
    for (const [id, lesson] of Object.entries(data.lessons)) {
      await setLesson(desktop, id);
      await waitText(desktop, "#lesson-title", lesson.title);
      assert.equal(await desktop.locator("#editor").count(), 1);
      assert.equal(await desktop.evaluate(() => window.originalCourseEditor === document.querySelector("#editor")), true);
      assert.deepEqual(await desktop.locator("#steps details").evaluateAll(items => items.map(el => el.open)),
        lesson.steps.map((_, index) => index === 0));
    }

    const mobile = await browser.newPage({ viewport: {width: 390, height: 844}, isMobile: true, hasTouch: true });
    errorsOf(mobile);
    await mobile.goto(base + "/");
    await waitText(mobile, "#lesson-title", data.lessons.hello.title);
    assert.equal(await mobile.locator("#sidebar").isVisible(), false);
    await mobile.locator("#mobile-nav").tap();
    assert.equal(await mobile.locator("#sidebar").isVisible(), true);
    await waitText(mobile, "#sidebar #progress-label", "已学 0 / " + lessonCount);
    assert.equal(await mobile.locator("#sidebar #progress").isVisible(), true);
    const variables = mobile.locator('#catalog a[href="#variables"]');
    await variables.locator("xpath=../summary").tap();
    await variables.tap();
    await waitText(mobile, "#lesson-title", data.lessons.variables.title);
    assert.equal(await mobile.locator("#sidebar").isVisible(), false);
    await mobile.locator("#jump").tap();
    assert.equal(await mobile.evaluate(() => document.activeElement.id), "run");
    await mobile.locator("#run").tap();
    await waitText(mobile, "#stdout", data.lessons.variables.expected);
    assert.equal(await mobile.evaluate(() => document.documentElement.scrollWidth <= innerWidth), true);
    await mobile.screenshot({path: path.join(artifacts, "mobile.png"), fullPage: true});
    assert.deepEqual(errors, []);
    console.log("Passed desktop and mobile flows, stage cases, Go tests, stale run handling, and all", lessonCount, "lesson switches.");
    console.log("No browser console warnings, console errors, or uncaught page errors.");
  } finally {
    await browser.close();
  }
})().catch(error => { console.error(error); process.exitCode = 1; });
