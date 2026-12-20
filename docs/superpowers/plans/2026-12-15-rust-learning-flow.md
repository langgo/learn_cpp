# Rust Learning Flow Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** 让读者在预测前看见精确实验改动，并用一次点击完成当前课节后进入下一节。

**Architecture:** 复用课程 API 已有的 `experiment.file/from/to`，由前端用纯文本节点渲染变更预览。进度仍使用现有 `completed` 集合和 localStorage，只把完成按钮从切换状态改为单向完成后导航。

**Tech Stack:** 原生 HTML、CSS、JavaScript；Node.js + Playwright 真实浏览器验收。

**Spec:** `docs/superpowers/specs/2026-12-15-rust-learning-flow-design.md`

## Global Constraints

- 不修改课程内容 JSON、Rust 执行器和进度存储格式。
- 变更文本必须通过 `textContent` 渲染，不能按 HTML 解释源码。
- 实验预期在应用修改前仍保持折叠。
- 不增加第三方依赖。

## Review Focus

- `from` 或 `to` 是多行、包含尖括号或引号时，源码必须原样显示而非成为 HTML。
- `to` 为空时，应明确显示“删除，不插入代码”。
- 当前课已完成时再次点击，不能取消完成状态。
- 倒数第二节点击后必须进入最后一节；最后一节点击后必须停留并完成。
- 390px 下长源码预览不能导致整页横向溢出。

---

### Task 1: 实验变更预览

**Files:**
- Modify: `rust-interactive/scripts/browser_check.cjs`
- Modify: `rust-interactive/index.html`
- Modify: `rust-interactive/app.js`
- Modify: `rust-interactive/style.css`

**Interfaces:**
- Consumes: 课程 API 的 `lesson.experiment.file/from/to`。
- Produces: `#experiment-file`、`#experiment-from`、`#experiment-to` 三个只读展示节点。

- [ ] **Step 1: Write the failing browser test**

新增学习流程检查：在点击 `#apply-variant` 前断言三个节点分别等于目标实验的文件名、`from`、`to`，并断言 `#variant-expected` 未展开；另用浏览器内隔离响应覆盖一个空 `to` 的实验，断言显示删除说明。

- [ ] **Step 2: Run test to verify it fails**

Run: `node rust-interactive/scripts/browser_check.cjs --learning-flow`

Expected: FAIL，因为结构化预览节点尚不存在。

- [ ] **Step 3: Implement the preview**

在实验提示和预测框之前加入静态结构；`selectLesson(id)` 使用已有 `text()` 写入文件名和替换文本。`to === ''` 时写入 `（删除，不插入代码）`。CSS 只允许代码块自身横向滚动。

- [ ] **Step 4: Run focused test**

Run: `node rust-interactive/scripts/browser_check.cjs --learning-flow`

Expected: 预览相关断言 PASS。

### Task 2: 标记已学并进入下一节

**Files:**
- Modify: `rust-interactive/scripts/browser_check.cjs`
- Modify: `rust-interactive/app.js`
- Modify: `rust-interactive/index.html`

**Interfaces:**
- Consumes: `ordered`、`completed`、`saveProgress()` 和现有 hash 导航。
- Produces: `completeAndNext()`；非末节按钮文案“标记已学并下一节”，末节文案“标记已学”；该按钮位于底部 `.forward-actions` 中，紧邻“下一节”左侧。

- [ ] **Step 1: Write the failing browser tests**

在真实课程中选择相邻两节：桌面与390px都断言`.forward-actions`中的顺序为完成按钮、下一节按钮且同一行；点击后断言原课 ID 在 localStorage 的完成集合中、当前课变为下一节；返回原课再次点击后仍完成。打开最后一节，点击后断言完成且 hash 不变。

- [ ] **Step 2: Run test to verify it fails**

Run: `node rust-interactive/scripts/browser_check.cjs --learning-flow`

Expected: FAIL，因为现有按钮只切换完成状态且不导航。

- [ ] **Step 3: Implement `completeAndNext()`**

函数把当前 ID 加入 `completed`，调用 `saveProgress()`，有下一节时调用既有 `navigate(1)`。`updateProgress()` 根据是否末节设置按钮文案；已学不再显示“取消标记”。

- [ ] **Step 4: Run focused and full frontend checks**

Run: `node rust-interactive/scripts/browser_check.cjs --learning-flow`

Expected: 全部学习流程检查 PASS。

Run: `node --check rust-interactive/app.js && node --check rust-interactive/scripts/browser_check.cjs`

Expected: 两个文件语法检查均退出 0。

Run: `node rust-interactive/scripts/browser_check.cjs --navigation`

Expected: 桌面与 390px 全课导航检查 PASS，浏览器错误、警告、外部请求均为 0。

### Task 3: 回归与记录

**Files:**
- Modify: `rust-interactive/VERIFICATION.md`

**Interfaces:**
- Consumes: Task 1–2 的浏览器回执。
- Produces: 与当前前端 SHA 和课程节数绑定的学习流程验收记录。

- [ ] **Step 1: Run course regression**

Run: `python3 -B -m unittest discover -s rust-interactive/tests -q`

Expected: 全部课程/执行器回归 PASS。

- [ ] **Step 2: Record exact evidence**

记录命令、课程节数、前端 SHA、学习流程检查数量、桌面/390px结果和回执路径；不把旧 576 节回执写成当前全量结论。

- [ ] **Step 3: Check whitespace**

Run: `git diff --check -- rust-interactive docs/superpowers`

Expected: 退出 0 且无输出。
