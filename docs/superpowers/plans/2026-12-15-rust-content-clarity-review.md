# Rust Content Clarity Review Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** 顺序复核并优化583节Rust教程的全部读者可见内容，把可复用的表达清晰度门槛同步到教程 Skill。

**Architecture:** 先保存旧 Skill 与两处真实失败，再从正式课序生成不可漏项的复核清单。启发式扫描只定位候选，人工逐节判断并用账本证明覆盖；课程和 Skill 分别执行回归。

**Tech Stack:** JSON、Markdown、Rust 1.100.1、Python 3 标准库、现有课程验证器与 Skill 测试。

**Spec:** `docs/superpowers/specs/2026-12-15-rust-content-clarity-review-design.md`

## Global Constraints

- 保留技术事实、限定、答案、课序、来源与代码行为。
- 不机械替换含混词；每处修改必须读完整课节和对应代码。
- 按正式课序逐节记账，未修改课节也要记录。
- 正式文件用 `apply_patch` 修改；临时提取、候选和回执放 `.agents/rust-course/clarity-review/`。
- 当前补课 agent 保留原句柄；先复核其不涉及的域，交付后再复核它修改的域。

## Review Focus

- 借用结束是否被误写成值已释放，或反过来。
- 绑定、值、引用、所有权和资源是否被“变量/对象/它”混称。
- 普通函数、方法、宏和语法结构的调用主体是否明确。
- 同一领域的动作、关系、值和类型是否被误当成同义词，目录名能否直接对应课内代码。
- “不是……”之后是否给出真实发生的机制。
- 语句结束、最后使用、块结束、函数返回等时间边界是否可区分。
- 实验前的讲解是否提前泄露唯一改动、结果或诊断，使“先预测”失去作用。

---

### Task 1: 建立 RED 基线和完整清单

**Files:**
- Create: `.agents/rust-course/clarity-review/baseline.json`
- Create: `.agents/rust-course/clarity-review/lesson-order.json`
- Create: `.agents/rust-course/clarity-review/review-ledger.json`
- Create: `.agents/rust-course/clarity-review/scripts/build_inventory.py`

**Interfaces:**
- Consumes: `content/course.json`、583个 `lesson.json` 和课节源码。
- Produces: 顺序清单、逐节全文提取、高风险候选和空白复核账本。

- [ ] 保存 `ownership-010`、`ownership-012` 修改前原句、用户问题和失败分类。
- [ ] 快照旧 Skill，记录文件 SHA。
- [ ] 生成正式课序，断言583个唯一ID与声明计数一致。
- [ ] 生成十个主题、全部类别和583个课节标题的目录清单，逐项记录复核结论。
- [ ] 提取每节全部读者文本及源码注释，标记含混代词、无正面机制的否定、多个时点挤在一句等候选。
- [ ] 运行清单自检，确认首尾ID、每域数量和总数。

### Task 2: 用真实失败改进 Skill

**Files:**
- Modify: `skills/creating-interactive-tutorials/SKILL.md`
- Modify: `skills/creating-interactive-tutorials/references/lesson-patterns.md`
- Modify: `skills/creating-interactive-tutorials/evals/evals.json`
- Modify: `skills/creating-interactive-tutorials/VERIFICATION.md`
- Modify or create: `skills/creating-interactive-tutorials/tests/` 内必要的结构回归。

**Interfaces:**
- Consumes: Task 1 的两处旧 Skill 失败证据。
- Produces: 可供 Task 3 使用的清晰度契约与至少三个新评估情境。

- [ ] 新增评估情境，预期输出必须正面解释主体、动作、对象、时点和结果。
- [ ] 在课节范式加入正反例，在主 Skill 的编写和试读门槛引用该契约。
- [ ] 以修订后的契约复核两处 RED 句子及至少一处未参与设计的相邻课节。
- [ ] 运行 quick validation、Skill 单元测试与评估 ID 连续性检查。

### Task 3: 按目录顺序复核583节

**Files:**
- Modify: `rust-interactive/content/*/lessons/*/lesson.json`
- Modify when needed: `rust-interactive/content/*/lessons/*/*.rs` 及项目源码注释。
- Update: `.agents/rust-course/clarity-review/review-ledger.json`

**Interfaces:**
- Consumes: Task 1 顺序清单与 Task 2 清晰度契约。
- Produces: 583行完整账本和经过复核的课件。

- [ ] 先逐项复核主题名和类别名，再按 foundations、control、ownership、modeling、traits、library、resources、engineering、concurrency、supplements 的正式课序处理课节标题与正文。
- [ ] 每节通读问题、规则、步骤、实验、测验、源码注释；只修改确实含混或不一致的文本。
- [ ] 每个域结束时校验账本数量、JSON和该域受影响课节；保留修改原因。
- [ ] 补课 agent 交付后，再处理 resources、engineering、concurrency，避免覆盖并行修改。

### Task 4: 全量验证和效果记录

**Files:**
- Modify: `rust-interactive/VERIFICATION.md`
- Modify: `skills/creating-interactive-tutorials/VERIFICATION.md`
- Create: `.agents/rust-course/clarity-review/reports/` 下的最终回执。

**Interfaces:**
- Consumes: Task 2–3 的最终文件和完整账本。
- Produces: 全课、浏览器与 Skill 的同版证据。

- [ ] 校验账本恰好覆盖583个ID且顺序一致；抽查每种问题类型的修改前后。
- [ ] 运行课程结构、目录、链接和全部33项回归。
- [ ] 用 Rust 1.100.1 全量运行583个原例与583个实验。
- [ ] 运行桌面/390px学习路径与必要浏览器回归，绑定最终源码SHA。
- [ ] 运行 Skill quick validation、全部单元测试和评估结构检查。
- [ ] 更新课程与Skill验证记录，明确这次证明的是表达清晰度流程和实际运行，不声称自动判断所有文风问题。

### Task 5: 恢复原 Goal

**Files:**
- Update: `.agents/rust-course/CONTINUATION.md`

- [ ] 接收并核验现有补课任务，不重复派发。
- [ ] 冻结内容新批次，继续独立出题、盲答、去重、逐规则评分与连续五轮10/10。
- [ ] 完成独立发布复核和严格 `--require-proof` 门槛后再标记 Goal complete。
