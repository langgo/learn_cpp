# Rust 互动教程

面向零编程基础读者的中文 Rust 2024 交互教程。已按确认方案完成15章目录与教学内容重整，共943节：817节语言／标准库主干，126节异步、JSON与Web内容。三层目录为主，必要时增加子主题形成四层。

最终版943节原例／实验、92项测试、11个项目阶段的33份起点／参考／核心错误实现已验证；桌面与390px窄屏交互、真实Cargo导出通过。章节与取舍见 [RESTRUCTURING.md](RESTRUCTURING.md)，验证范围和限制见 [VERIFICATION.md](VERIFICATION.md)。

历史三套评分92／100、91／100、75／80及用户接受决定原样保留，不宣称旧五阶段自动门禁全部通过。本次不重新出题，也不继承旧真人新手或独立发布门槛。

## 打开课程

需要 Python 3.9 或以上。下方命令固定使用本次已验证的 Rust 1.100.1。课程采用Rust 2024 edition，2026-12-19再次核对官方稳定渠道为1.100.1，并按该版本复验。网页编辑器使用原生 JavaScript，运行时无需 npm 包。源码、输入和参数交给本机服务，由 Rust/Cargo 实际编译运行。 [Rust 官方发布记录](https://blog.rust-lang.org/releases/)

在本课程目录执行（在仓库根目录时先 `cd rust-interactive`）：

```bash
rustup run 1.100.1 rustc --version
# 仅缺少工具链时：rustup toolchain install 1.100.1 --profile minimal --component rustfmt --component clippy --no-self-update
export RUST_TUTORIAL_RUSTC="$(rustup which --toolchain 1.100.1 rustc)"
export RUST_TUTORIAL_CARGO="$(rustup which --toolchain 1.100.1 cargo)"
export RUST_TUTORIAL_RUSTDOC="$(rustup which --toolchain 1.100.1 rustdoc)"
python3 -B scripts/prepare_runtime.py
python3 -B scripts/serve.py --port 8770
# 并行启动独立副本可用 --port 0，由系统分配空闲端口。
```

打开 <http://127.0.0.1:8770/>。页面先读取轻量目录，再按需读取当前课节，不在打开时下载全课源码。更新 Python 服务代码后需要重启服务，并刷新已经打开的页面；服务要求浏览器重新验证脚本和课件缓存。三个环境变量让编译、Cargo 操作和文档测试使用同一工具链，即使系统默认版本不同也可运行。首次准备按已有锁文件下载声明的 Tokio/Axum 依赖；缺少锁文件时才生成。课节运行使用本地已准备依赖。准备、运行和验证产物都放在本课程的 `.agents/rust-course/`，独立副本不会写入课程父目录。编译JSON回执每流最多1MiB，程序和测试输出每流最多128KiB，超限会停止本次进程；这不是任意代码安全沙箱。服务仅监听本机，适用于个人学习；编辑的代码以当前用户权限运行。

普通单文件例也可独立运行：

```bash
mkdir -p .agents/manual-run/build
rustup run 1.100.1 rustc --edition=2024 -W warnings content/01-foundations/lessons/foundations-001/main.rs -o .agents/manual-run/build/rust-hello
.agents/manual-run/build/rust-hello
```

完整 [知识点大纲](CATALOG.md)、[验收范围与深度](COVERAGE.md)及[资料来源](SOURCES.md)分别记录课程内容、全面性契约和参考依据。已下载的完整中文PDF、英文书籍及官方教程见 [Rust资料目录](../book/rust/README.md)。

## 怎样学

确认后的路线为：起步类型 → 函数控制 → 所有权借用 → 结构体枚举模式 → 泛型trait闭包 → 缺失与错误 → 文本集合迭代 → 模块Cargo宏测试 → 资源管理 → I/O与CLI → 标准线程同步网络 → unsafe边界 → Tokio → Serde/JSON → 有状态Axum。完整分类见 [重整清单](RESTRUCTURING.md)。

旧工程起步域已清理：重复检查内容合入首个Cargo课；new/init、泛型实例代码生成、多目标与feature、edition对照四项独立能力保留在第08章，不因清理丢失。旧ID、链接和草稿不承诺兼容。

每节先运行原例，再展开讲解并定位代码。动手实验会在预测框前列出文件、原代码和唯一改动；先写预测，再点“应用这一处修改”并运行，实验预期默认折叠。理解题要求解释新的情境。目录按章节、类别、课节展开；有明确分支的类别可增加子主题形成四层，课节显示先修链接。目录搜索框下方提供“全部展开”和“全部折叠”，统一控制章、类别及子主题，不清空搜索、不切换当前课节，也不改变正文讲解的展开状态；之后切课仍会自动展开所选课节的目录路径。完成当前课节后，可点“标记已学并下一节”。

编辑器支持 Rust 高亮、行号、步骤双向定位和多文件切换。`Ctrl+Enter` 或 `⌘Enter` 执行当前课节。自动编译检查默认开启，停顿后检查当前源码。可以关闭或手动检查。编译错误、运行错误、超时及逐步 Cargo 回执分别显示。导出按钮下载当前 Cargo 项目，并附带 RUNNING.md 运行说明（已有同名文件时另取文件名）。说明包含本次源码对应的执行方式、参数和标准输入；课节已有的 README 保持原文。已有的 `Cargo.lock` 会原样保留，并用本地依赖检查锁定解析。缺少锁文件时，导出会尝试离线生成。检查或生成失败时，草稿仍可下载，页面会显示锁文件的状态。

阶段项目提供未完成的起始代码与验收用例。先运行起始程序观察失败，再实现指定部分；参考实现和实验用于比较。

## 验证与维护

只验证一节、全课结构或全量原例和实验：

```bash
python3 -B scripts/verify_course.py --lesson foundations-001
python3 -B scripts/verify_course.py --structure-only --all
python3 -B scripts/verify_course.py --all --jobs 2
python3 -B -m unittest discover -s tests -v
# 浏览器验收需已有 Playwright 与 Chrome；可用 PLAYWRIGHT_MODULE 指定已安装模块路径。
node scripts/browser_ownership_check.cjs
```

本次按章节逐步实施与验证，不重新出题，也不继承旧五阶段或真人新手门槛；教程写法参考 [教程创作Skill](../skills/creating-interactive-tutorials/SKILL.md)。课件格式见 [CONTENT-FORMAT.md](CONTENT-FORMAT.md)，维护步骤见 [MAINTENANCE.md](MAINTENANCE.md)。
