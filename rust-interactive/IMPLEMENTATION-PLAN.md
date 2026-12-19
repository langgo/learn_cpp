# Rust 交互教程实施计划

> 当前正式版15章、943节，逐章重整和最终同版验证已完成，见 [RESTRUCTURING.md](RESTRUCTURING.md) 与 [VERIFICATION.md](VERIFICATION.md)。下方是首版实施计划及历史勾选，不是当前任务清单。旧三套92／91／75分保留，其余套题不执行、不补造勾选；本次不继承旧五阶段、真人新手或独立发布门槛。

> 执行以当前 AGENTS.md、教程 Skill、用户范围和宿主工具为准。历史计划不授权委派、不要求不存在的子 Skill，也不覆盖当前验收条件。

**Goal:** 使用交付时最新的 Rust 稳定工具链制作中文 Rust 2024 完整交互教程。按实际缺口增加课节，包含 CLI、异步项目以及 Tokio 和 Axum 补充，并完成所选教程 Skill 的严格验收。

**Architecture:** 正式课程位于 rust-interactive。每节使用可人工阅读的 JSON 讲解和独立源码、输入、输出；同一份课件供网页、目录和验证使用。Python 标准库服务在本机调用 Rust/Cargo，网页提供分层目录、编辑器、真实检查和运行结果。

**Tech Stack:** Rust 2024、Python 标准库、浏览器原生 JavaScript；异步和 Web 使用锁定的 Tokio、Axum、Serde，按实际测试需要引入 Tower、http-body-util、Reqwest。

**Spec:** 以 Rust 语言和标准库为主干。内容、顺序及验收条件见 [DESIGN.md](DESIGN.md)。

## Global Constraints

- 不改其他课程实现、不改参考书籍标题和内容；Agent 临时资料按 AGENTS.md 存入 .agents/rust-course。
- 课节数按知识覆盖调整。每节有可观察规则、源码、实跑结果、单改实验、迁移题及公开出处。
- 先修按稳定 ID 明确列出；所有权、Result、闭包、trait 与 async 不隐藏在启动模板中。
- 基础课节标准库优先；依赖按 profile 明确列出，固定 Cargo.lock；自动检查不隐式安装依赖。
- 本机单用户执行，监听 127.0.0.1；限制代码/输入/输出/并发和时间，取消后回收子进程。
- 三个项目有正常、空、错误及适用的异步/HTTP边界用例；至少一个错误实现必须被用例拒绝。
- 本次用户调整覆盖条件为五阶段各2套（Skill暂不修改，已有第一套原分保留），题量100/80/60/40/20，比例严格大于0%/20%/40%/60%/80%；通过后停止扩展命题，再通过全课运行、项目、双屏、独立试读、维护及发布复核。

## Review Focus

- 编辑、切课后旧诊断或运行结果不得覆盖当前内容。
- 多文件课节的当前编辑内容须实际参与 check/run/test 和完整项目导出。
- UTF-8、空输入、非法转换和缺键有实际用例；并发不依赖时间或线程顺序。
- Future取消、JoinHandle detach、abort、timeout、通道关闭分别可验证。
- Web提取拒绝、业务错误、状态变化、Router测试和真实HTTP都须核对。

## Tasks

### 1. 完整知识点大纲与来源映射

- [x] 在 content/course.json 维护十个能力域和完整知识点清单，人工可读的大纲保存为 CATALOG.md。首版 600 节，后续按实际覆盖继续增补。
- [ ] 各知识点记录唯一规则、类别、先修和章节出处；独立范围预审核对完整基础项。
- [ ] 对同域近题、同API不同场景进行去重，保留不同的必要判断。

### 2. 执行器与两个交互试作

Files: scripts/runner.py、scripts/serve.py、scripts/verify_course.py、tests/test_runner.py、index.html、app.js、editor.js、style.css。

Interfaces: runner.execute(files, action, profile, input_text, args) 返回 stdout/stderr/exit_code/diagnostics；GET /api/course 返回同源课程；POST /api/run 调用当前文件；POST /api/cancel 停止该次执行。

- [x] 先用测试固定可运行程序、相关编译错误、运行panic、多文件测试、超时与取消行为。
- [x] 实现独立执行目录与正确的 rustc/Cargo 命令，保留原始诊断和退出状态。
- [x] 先验证一个无依赖程序，再验证带Tokio和tests文件的Cargo课节。
- [x] 浏览器从正式入口键盘修改、检查、运行、定位、还原、导出；桌面和窄屏通过后才批量写正文。

### 3. 十域课件与三个项目

Files: content/<domain>/lessons/<id>/lesson.json、main.rs 或 src/tests 文件；expected.txt、input.txt、独立实验配置。

- [x] 根据已审大纲分域制作，文件所有权互不重叠；正文用短句，步骤指向实际代码。
- [ ] 同时编译运行原例与单改实验；编译错误匹配应讲规则，不只检查退出非零。
- [ ] 为CLI、Tokio处理器和Axum任务服务提供起始实现、正确实现和失败用例证明。
- [ ] 统一合并后做全课结构、链接、先修、代码定位、去重和实跑。

### 4. 独立教学覆盖与修课

- [x] 冻结正式课件，从首轮开始计分；题面与作者解析分别保存。
- [ ] 获准后，零课件上下文作者按十域和固定深度独立命题，独立解题者先保存盲答；检查本套分布、实跑、逐规则引用与评分，跨套重复允许。
- [ ] 漏教按原快照计零；每套结算后定向补课、实跑、冻结下一套。按当前五阶段继续，未过只重试该阶段，不因重复提高深度。
- [ ] 独立复核真实派发、历史近题、盲答、引文与回执，通过严格check命令。

### 5. 读者、维护与最终交付

- [x] 桌面/窄屏实测，并在同一页面连续切换全课，检查监听器和异步结果寿命。
- [ ] 独立新手按固定版先修试读与迁移题；问题修订后复验。
- [ ] 独立副本从干净目录启动、增移课节、更新结果和生成，验证维护路径。
- [ ] README、CATALOG、SOURCES、MAINTENANCE、VERIFICATION 与仓库入口一致。
- [ ] 所有验收通过后将Goal标为complete，交付入口和实际验证范围。
