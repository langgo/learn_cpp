# Rust 教程来源记录

检索日期：2026-12-15。资料下载见 [本地书籍与资料](../book/rust/README.md)，逐次请求、下载路径、字节数和 SHA-256 见 [下载清单](../book/rust/downloads.json)。失败请求保留，不记为已取得资料。

当前正式版15章、943节；学习顺序见 [RESTRUCTURING.md](RESTRUCTURING.md)，课节ID与具体出处见 [CATALOG.md](CATALOG.md)。下方原十域及编号、研究计划属于其实施时点，不作为当前目录。当前验证结果见 [VERIFICATION.md](VERIFICATION.md)。

下表列出研究时实际阅读的范围。每节的 `references` 字段记录相关条目和直达链接，网页在每节末展示。

| 课节 | 规则核对来源 |
|---|---|
| foundations-001–075、control-001–054 | Rust Book 第 3 章、Reference 的字面量、表达式、语句、模式与常量求值 |
| ownership-001–066、modeling-001–062 | Rust Book 第4、5、6、10章，Reference 生命周期、模式与 `non_exhaustive`；String、str、Option、Result 标准库文档 |
| traits-001–075 | Rust Book 泛型与 trait，Reference 的 trait、实现和类型约束；std::convert、std::ops 与 Iterator 契约 |
| library-001–105 | 标准库集合、字符串、切片、迭代器、闭包相关文档，Rust by Example 对应最小例 |
| resources-001–073 | Rust Book 错误处理与智能指针，标准库 Option/Result、Rc/Weak、Cell/RefCell、mem 与 Unix 文件元数据，以及 Reference 的析构和 unsafe 边界 |
| engineering-001–081 | Cargo Book 的依赖声明、解析和多版本类型，rustdoc Book、Reference 的模块与声明宏、标准 I/O，以及 Command-Line Rust 的公开项目测试 |
| concurrency-001–047 | Rust Book 第 16 章，std::thread、std::sync 与 atomic 的具体接口契约 |
| supplements-001–062 | Tokio 官方教程和锁定版本 API、Serde 属性文档、Axum 官方示例与 API，包括请求匹配的 `MatchedPath` |

2026-12-18 第一批精简后，所有权章节保留 44 节，具体有效 ID 和来源以 [CATALOG.md](CATALOG.md) 及各节 references 为准；上表与后面的轮次条目是历史阅读范围，不表示已删除专题仍在当前课程内。取舍见 [OPTIMIZATION.md](OPTIMIZATION.md)。

范围中的编号是稳定ID。实际学习顺序及先修以[目录](CATALOG.md)为准，个别ID因先修调整不按数字排序。每节只以其列出的具体文档支撑规则，不把整本书笼统算作已读证据。

2026-12-16 补查了标准库 `Read::read_to_string`、`Read::chain`、`Read::by_ref`、`BufRead::fill_buf`、`BufRead::consume`、`OpenOptions::append` 和 `Seek::stream_position` 的方法契约。工程 063–066 分别验证编码失败后的缓冲与输入状态、缓冲消费、顺序读取及追加模式，每节保留直达方法的出处。在 Rust 1.100.1 上分别实跑内存 Cursor 和实际文件，确认不能把某一种读取器的错误后位置推广成接口保证。

第 61、62 轮补课核对了 `std::num::NonZeroU16`/`NonZeroUsize` 的零值拒绝与 niche 占用、闭包内 `return` 的作用域、两个 `&mut self` 方法借用整个实例、`Box<dyn Trait>` 默认 `static` 对象生命周期、trait 方法返回 `impl Trait`、`Read::read_to_end` 重试 `Interrupted`、声明宏局部绑定卫生性、`AssertUnwindSafe`、Axum 多层 `layer` 顺序、`Box::leak`、serde 内部标签枚举、`SeekFrom::End` 负偏移、Cargo 文档测试只收集库目标、`AtomicU8::fetch_add` 环绕和 Tokio `JoinError::into_panic`。对应课节为 modeling-052/053/054、control-049、traits-069/070、resources-066/067/068、engineering-072、supplements-049/050/051。

第 57、58 轮补课核对了下列具体契约。基础 067 使用 f64 的相邻值与符号零，资源 065 使用 assert! 的失败消息求值规则。[f64::next_up](https://doc.rust-lang.org/std/primitive.f64.html#method.next_up) · [assert! 自定义消息](https://doc.rust-lang.org/std/macro.assert.html#custom-messages)

建模 051 核对守卫通过后的按值移交，集合 091 核对合并后重复键的值与来源表状态。工程 067 核对 Unix 路径解析，工程 068 核对 libtest 三种实际选择结果。[匹配守卫](https://doc.rust-lang.org/reference/expressions/match-expr.html#match-guards) · [BTreeMap::append](https://doc.rust-lang.org/std/collections/struct.BTreeMap.html#method.append) · [canonicalize](https://doc.rust-lang.org/std/fs/fn.canonicalize.html) · [运行测试](https://doc.rust-lang.org/book/ch11-02-running-tests.html)

## 本次范围核定（2026-12-18）

独立研究仅依据公开资料，不读取课程、私有评分或旧答案，核定编程初学者所需的主干、关键分支和十域落点。实际阅读 Rust 1.100.1 固定文档的 Book 1.2/1.3、3.1/3.2/3.3、4.1/4.2、6.1/6.2、9.2、10.1/10.2/10.3、11.1/11.3、13.1/13.2、16.1–16.4 的相关段落；Reference 数值类型与数值转换/溢出；std 的 char/str、集合选型、I/O/路径、From/TryFrom、Mutex/Arc/Future；Cargo manifest、lock、profiles、test 和 Edition Guide 2024 的相关条目。整页取得不等于全文已读，未编译这些官方示例。

补充实际读取 Tokio 1.54.2 的 spawn、Mutex、select、timeout、spawn_blocking 和mpsc；Axum 0.8.9 的State、提取顺序、错误处理、DefaultBodyLimit、graceful shutdown及官方testing示例。JSON、HTTP和生产安全未作专题全文研究。另读Rustlings公开索引与五个未解基础练习，不读solutions、不把公开题库记为验收成绩。

据此保留十域和三条结课路线，把“全面”限定为目标任务需要的语言机制、标准库主干、关键分支与查文档能力，不穷举API和叶子组合。官方Book预设其他语言经验，本课程仍需补足零基础解释。固定范围见 [COVERAGE.md](COVERAGE.md)，研究不表示课件或五阶段已经通过。

本次核对Book、Rust、Cargo的MIT/Apache许可文件，以及Tokio/Axum/Rustlings对应公开MIT许可；仅作来源使用边界，不外推所有网页或商业书版权，不再分发完整原文和题解。

## 第二套缺口补齐的来源（2026-12-18）

实际读取固定Rust1.100.1的[u8::checked_add](https://doc.rust-lang.org/1.100.1/std/primitive.u8.html#method.checked_add)、[HashMap::remove](https://doc.rust-lang.org/1.100.1/std/collections/struct.HashMap.html#method.remove)、[BTreeMap::get/get_mut](https://doc.rust-lang.org/1.100.1/std/collections/struct.BTreeMap.html#method.get_mut)、[Reference悬垂访问与UB](https://doc.rust-lang.org/1.100.1/reference/behavior-considered-undefined.html)、[Book Copy类型列表](https://doc.rust-lang.org/1.100.1/book/ch04-01-what-is-ownership.html#stack-only-data-copy)、[Cargo清单目录环境](https://doc.rust-lang.org/1.100.1/cargo/reference/environment-variables.html#environment-variables-cargo-sets-for-crates)和[并行测试共享状态](https://doc.rust-lang.org/1.100.1/book/ch11-02-running-tests.html#running-tests-in-parallel-or-consecutively)的具体段落，不声明通读全部标准库。

Serde的[Option序列化说明](https://serde.rs/impl-serialize.html)实际读到None写为null、Some只写内部值。反序列化网页本次获取失败，另核对已锁定的Serde1.0.230和serde_json1.0.157源码：OptionVisitor成功包装Some、null得到None、其他JSON值按内部类型解析。正式出处为[serde_json反序列化源码](https://docs.rs/serde_json/1.0.157/src/serde_json/de.rs.html)及[Serialize实现](https://docs.rs/serde_json/1.0.157/src/serde_json/ser.rs.html)，不把本地缓存或临时提取路径作为学习入口。

新增说明并入九节现有课。原例/实验、初始化与容器等安全规则片段、精确终端命令及overflow-checks两配置均实跑；悬垂指针读仅静态核对，未运行。来源和实跑不追溯修改第一套92分、第二套91分，也不代替独立覆盖与交付验收。

## 收尾五项缺口的来源（2026-12-18）

实际读取固定Rust1.100.1的[String::pop](https://doc.rust-lang.org/1.100.1/std/string/struct.String.html#method.pop)与[from_raw_parts Safety](https://doc.rust-lang.org/1.100.1/std/slice/fn.from_raw_parts.html#safety)：末尾完整char、空串None，以及零长度仍需非null和对齐。裸指针切片危险例不执行，正式代码用安全空切片。

实际读取[fs::read_to_string](https://doc.rust-lang.org/1.100.1/std/fs/fn.read_to_string.html)、[其源码](https://doc.rust-lang.org/1.100.1/src/std/fs.rs.html#389-399)、Read文本读取与[RefMut](https://doc.rust-lang.org/1.100.1/std/cell/struct.RefMut.html)的具体相关段落。文件读取连接File::open与文本校验错误类别；RefMut不同于Result，方法可经守卫访问目标，不为i32或Vec添加不存在的is_err方法。实际编译两个负例核对E0599。

实际读取[Axum0.8.9 State提取源码](https://docs.rs/axum/0.8.9/src/axum/extract/state.rs.html)、[axum-core0.5.6 FromRef同型实现](https://docs.rs/axum-core/0.5.6/src/axum_core/extract/from_ref.rs.html)与[Rust1.100.1 Vec Clone源码说明](https://doc.rust-lang.org/1.100.1/src/alloc/vec/mod.rs.html#3832-3837)。完整State<App>提取调用App::clone；Vec克隆新容器与各元素，Arc字段则共同拥有内部数据。没有笼统推广所有Clone为深拷贝。

只核对上述规则及真实正例、负例，不声明通读全部标准库或框架源码。五项并入现有课；历史92／91／75分保持。用户确认阶段后停止命题，最终交付验证另记，不由来源阅读或局部实跑替代。

## 最后发布复核的三项说明（2026-12-19）

发布复核发现引用算术与可选克隆的讲解边界，现就地补入library-047/058、supplements-026，不新增课或考试。实际读取固定Rust1.100.1的[数值Mul与引用转发实现](https://doc.rust-lang.org/1.100.1/src/core/ops/arith.rs.html#341-359)、[Option::cloned](https://doc.rust-lang.org/1.100.1/std/option/enum.Option.html#method.cloned)及其Some/None实现；读取[serde_json1.0.157 Value::as_str](https://docs.rs/serde_json/1.0.157/serde_json/enum.Value.html#method.as_str)并列展示的JSON表示与Rust文本，以及Display实现。

引用整数乘法是具体类型的实现，不推广任意&T自动支持算术；Option::cloned克隆存在的载荷、保留None，与Iterator同名方法分开；Value的Display保留JSON字符串外层引号，as_str取出的Rust文本不含该外层引号。三课原例／实验、三个安全规则探针与双屏6项通过，独立定向复核三项confirm；最后修订后的全823与67测试通过。原快照与92／91／75分保留，评分异议另记，不用新说明证明旧版已经教过。

## 主线材料与已读范围（历史研究表）

| 资料 | 实际阅读范围 | 用途 / 计划能力域 |
|---|---|---|
| [The Rust Programming Language](https://doc.rust-lang.org/stable/book/) | 全书目录；第 1 章安装/首程序/Cargo；3.1–3.3 变量、完整整数家族、溢出、表达式和函数；4.1–4.3 所有权、引用规则和切片；9.2 Result；10.1 泛型与 10.3 生命周期；16.1 线程 | 语言主线，01–04、06–08 |
| [Rust Reference](https://doc.rust-lang.org/reference/) | 全书快照与类型、生命周期省略、模式、未定义行为条目检索；never type 与版本变化核对 | 对容易产生歧义的规则再读精确条目；已下载全文不表示全文已读 |
| [Rust by Example](https://doc.rust-lang.org/rust-by-example/) | 类型别名、转换、Box、线程与 Path 的示例段落 | 最小例的写法与标准库边界，01、06–08 |
| [Comprehensive Rust](https://google.github.io/comprehensive-rust/) | 基础目录、练习结构、类型与值、控制流、引用、用户类型；中文 PDF 前三页及目录 | 检查先修和分节，01–04；其余章节后续随课核对 |
| [100 Exercises To Learn Rust](https://rust-exercises.com/100-exercises/) | 基础计算目录与函数；布尔条件、溢出和转换；线程章节的借用、双向通道、Client、Send/Sync；公开 IsEven trait 起始题及测试 | 独立任务与关键分支，01–04、08；测试明确包含零和负数 |
| [Rustlings](https://github.com/rust-lang/rustlings) | info.toml 练习索引；move_semantics2、options2、errors4、iterators3、threads3 的完整题面及测试 | move 后使用、嵌套 Option、合法值校验、Result 收集与整数除法边界、通道克隆和关闭，03、05、06、08 |
| [Effective Rust](https://effective-rust.com/) | 目录；Item 1、3、11、12、14、17 的关键段落 | 类型建模、Option/Result、Drop、泛型与 dyn、生命周期、死锁边界，03–06、08 |
| [Rust Design Patterns](https://rust-unofficial.github.io/patterns/) | 目录；借用型参数、构造器、Default、析构、take/replace、动态分发等条目定位 | 后续补充惯用写法；目录定位尚不能作为规则已教的证据 |
| [Command-Line Rust](https://github.com/kyclark/command-line-rust) | 项目入口与 02_echor/tests/cli.rs：无参数失败、参数输出、关闭换行的完整测试 | CLI 阶段的真实验收形态，07；课程实现将独立编写 |
| [Rust 程序设计语言 简体中文版](https://kaisery.github.io/trpl-zh-cn/) | 中文完整 PDF 的标题与目录，英文主线的中文术语核对；另取得全文 HTML | 中文术语参考。使用语言规则时回查当前官方英文版本 |
| [Rust 语言圣经](https://github.com/sunface/rust-course) | 项目 README、原始 Markdown 目录、作者发布的 2026-11-23 PDF。读 PDF 第 56、62–65 页的所有权、引用与借用 | 核对中文读者能看到的两类说法。课程写“创建引用”“可变借用持续到最后一次使用”，引用类型名称以 Rust Reference 的 shared reference 和 mutable reference 为准 |
| [Brown 的交互式 Rust Book](https://rust-book.cs.brown.edu/experiment-intro.html) | 交互说明和所有权章的引用、借用说明 | 对照测验反馈、所有权示例和编辑器内的可观察结果 |

## 用户增加的异步与 Web 范围（历史研究表）

| 资料 | 当前状态 | 用途 |
|---|---|---|
| [Tokio 官方教程](https://tokio.rs/tokio/tutorial)及 spawning/shared-state/channels/select/testing | 已读任务的 'static/Send 条件、MutexGuard 跨 await、短临界区锁、mpsc/oneshot、背压、drop Future 取消、跨 select 恢复 Future、暂停时间的测试段落；尚未实跑 | runtime、任务、锁与 await、通道、选择、取消和异步测试，09 |
| [Axum 文档](https://docs.rs/axum/latest/axum/)及官方 testing/todos 示例 | 已读文档概述和两个完整示例的路由、State、Json、测试代码；尚未实跑 | 路由、提取器、共享状态与接口测试，10；区分 Router oneshot 与本地 HTTP 测试 |
| [Serde derive](https://serde.rs/derive.html)、serde_json、Tower、Reqwest 文档 | 已取得；已读 derive 入口及 Axum 测试中的序列化和客户端用法；其他具体 API 后续逐项核对 | 序列化、服务测试和真实本地 HTTP 请求，10 |
| [Zero To Production In Rust](https://www.zero2prod.com/) | 作者公开样章 59 页已取得；已读前言与 PDF 第 21、26、36、46、56、59 页 | 稳定工具链、check/test 开发循环、首个健康接口、避免 await 永久服务使测试挂起、使用端口 0；原例使用 Actix，课程另写 Axum 对照 |

## 专题与候选

以下已找到公开入口。部分取得完整 HTML，部分仅取得目录或作者页面。当前不计为首版的完整阅读依据。

| 资料 | 状态与安排 |
|---|---|
| [The Cargo Book](https://doc.rust-lang.org/cargo/) | 全文快照；07 编写时读 manifest、依赖、feature、锁文件与测试 |
| [The rustdoc Book](https://doc.rust-lang.org/rustdoc/) | 全文快照；07 编写时读文档与 doctest |
| [The Rust Edition Guide](https://doc.rust-lang.org/edition-guide/) | 全文快照；核对 2024 edition 与旧例差异 |
| [Asynchronous Programming in Rust](https://rust-lang.github.io/async-book/) | 全文快照；Future 与 runtime 的概念参考，接口以当前 Tokio 文档复核 |
| [The Rustonomicon](https://doc.rust-lang.org/nomicon/) | 全文快照；unsafe 边界的精确条目后续核对 |
| [The Embedded Rust Book](https://docs.rust-embedded.org/book/) | 全文快照；嵌入式方向继续阅读 |
| [Learning Rust With Entirely Too Many Linked Lists](https://rust-unofficial.github.io/too-many-lists/) | 全文快照；所有权、Rc/RefCell 的进阶练习 |
| [Rust Atomics and Locks](https://mara.nl/atomics/) | 作者目录及九章正文快照；已查并发基础、原子操作、Relaxed 与 Acquire/Release 的同步前提，以及系统等待原语的开篇说明 |
| [Rust API Guidelines](https://rust-lang.github.io/api-guidelines/) | 全文快照；API 设计继续阅读 |
| [The Rust Performance Book](https://nnethercote.github.io/perf-book/) | 全文快照；测量与优化继续阅读 |
| [The Little Book of Rust Macros](https://lukaswirth.dev/tlborm/) | 全文快照；宏专题继续阅读 |
| [Command Line Applications in Rust](https://rust-cli.github.io/book/) | 全文快照；CLI 候选材料 |
| [Rust and WebAssembly](https://rustwasm.github.io/docs/book/) | 全文快照；Wasm 方向继续阅读 |
| [Rust Cookbook](https://rust-lang-nursery.github.io/rust-cookbook/) | 入口目录快照；需要具体任务时再读对应示例 |
| [Exercism Rust](https://exercism.org/tracks/rust/concepts) | 概念入口快照；独立迁移练习候选 |
| [Rust Adventure](https://www.rustadventure.dev/) | 入口快照；项目课程候选 |
| [Rust for Rustaceans](https://rust-for-rustaceans.com/) | 作者勘误页面已取得，出版社页返回 403；未取得整书 |
| [Programming Rust, 2nd Edition](https://www.oreilly.com/library/view/programming-rust-2nd/9781492052586/) | 已找到出版社入口，读取返回 403；未取得整书 |
| [Rust in Action](https://www.rustinaction.com/) | 作者介绍页已取得；未取得整书 |
| [Rust Web Development](https://www.simonandschuster.net/books/Rust-Web-Development/Bastian-Gruber/9781638351825) | 搜索发现出版社介绍；未下载、未读正文 |
| [Modern Web Development with Rust and Axum](https://leanpub.com/modernwebdevelopmentwithrustandaxum) | 搜索发现出版入口；未下载、未读正文 |

## 本次重整规则核对

逐章读取课件及对应规范，不因下载整页声称全文阅读。重点回查Rust Reference的型变／方法候选／布局与析构、std的PartialEq／TakeWhile／Take／Box::leak／needs_drop／UnsafeCell／原始切片、Cargo的目标／测试／运行环境，及固定Tokio、Serde和Axum的取消、关闭、数据形状和响应组合契约。

保留不成立疑虑及旧Atomic链接404记录；当前课节引用对应类型和方法，不能用旧错误URL冒证明。正常分支和有限探针实跑，危险分支只静态。全量原例／实验通过不等于访问了所有外部链接；本次仅核对实际规则来源与本地文档路径／锚点，不宣称逐页重读全部规范或第三方书籍。

## 版本与来源使用

官方 [1.100.0 发布页](https://blog.rust-lang.org/2026/11/12/Rust-1.100.0/) 已读 never type 等更新说明；[稳定版发行清单](https://static.rust-lang.org/dist/channel-rust-stable.toml)实际为 1.100.1，日期 2026-11-27。最初检索时，本机默认工具链为 1.96.0，课程使用独立的 1.100.1 验证。2026-12-16 清理临时构建目录后重新检查，PATH 中 rustc 和 cargo 均为 1.100.1，已用它复验当前课件。

本轮另用 crates.io 只读接口核对稳定依赖：Tokio 1.54.2、Axum 0.8.9、Serde 1.0.230、serde_json 1.0.157、Tower 0.5.3、http-body-util 0.1.5、Reqwest 0.13.5。原始回执见 [crate-versions.json](../book/rust/crate-versions.json)。这些版本已安装并用于课程实跑，std/tokio/web 的 Cargo.lock 保存在 runtime 下。课程按 Rust/Cargo 1.100.1 验证；执行器优先使用课程独立工具链，缺少时使用 PATH 中的编译器，启动时应核对其版本。

完整下载用于本地参考。课程例子独立编写；如保留原例，将注明出处、版本和补全部分。已直接取得 MIT 授权文本的资料包括官方 Rust Book、Rustlings 和中文译本；Comprehensive Rust 取得 Apache-2.0 文本。其余材料的具体许可证需按对应仓库文件核实，不从“免费在线阅读”推断再分发许可。

第 69、70 轮补课以课节中的官方直达接口为依据，核对了整数位轮转、赋值右侧先求值、文件名后缀拆分、未兑现的 expect lint、Tokio 测试运行时，以及 Vec::split_off、Iterator::partition、OpenOptions::truncate、二进制单元测试、原子类型的 get_mut/into_inner、Serde untagged 和 watch::send_if_modified。只把 Vec 的组内顺序作为本例性质；只把截断前提、原子独占访问和首次成功变体选择作为对应接口契约。

第 71–73 轮的十九项缺口对应十七节新增课和两节规则澄清。以课节列出的官方直达文档核对整数检查幂与有符号偏移、局部 item 作用域、构造器函数项与类型别名、Option::xor、From 与 as、数组映射与 each_ref、转义、可选切片拆分、迭代长度提示、BufWriter 拆解、Rc 取值、符号链接清理、Once 恢复及 JSON 非有限浮点。Mutex 的捕获边界按 Rust 1.100.1 实测说明，不把毒化标志作为事务或数据恢复保证。

第74–76轮补入含数据枚举数值转换限制、默认关联常量、限次反向拆分、assert_eq的Debug要求、原子异或旧值、溢出反向标志、scan状态与None、forbid等级、锁的Sync条件、零除数整除谓词、守卫期间访问限制、forget、DerefMut、字节记录、标准测试入口与Result提取拒绝。每节以列出的官方接口和当前工具链验证为依据。

2026-12-17集中补课另核对[表达式优先级与操作数求值](https://doc.rust-lang.org/reference/expressions.html#evaluation-order-of-operands)、[复合赋值的类型分支](https://doc.rust-lang.org/reference/expressions/operator-expr.html#compound-assignment-expressions)、[类型布局](https://doc.rust-lang.org/reference/type-layout.html)、[临时值清理](https://doc.rust-lang.org/reference/destructors.html#temporary-scopes)及[宏片段转发](https://doc.rust-lang.org/reference/macros-by-example.html#forwarding-a-matched-fragment)。独立预审按60项语言与54项标准库判断映射固定旧课件，当前草稿另行核对；规范不代替已教证据。

HTTP构造与HeaderMap按正式锁文件的[http 1.6.0](https://docs.rs/http/1.6.0/http/)核对。Axum在线文档构建使用的http1.3.1不作为本机接受字符范围依据。再次读取官方稳定渠道的pkg.rust条目为1.100.1，发行清单日期为2026-11-27。

第83–85轮按原740冻结版结算9/4/6分。后续补课读取官方signum、checked_next_power_of_two、str::split、Vec::reserve与reserve_exact、PathBuf扩展名、UdpSocket和Cargo panic配置的真实签名及正文；早先命中网页方法导航的摘录不作合同依据。整数Sum输入支持类型另核对Rust1.100.1的core/iter/traits/accum.rs实现宏，async trait返回契约参考Rust1.75官方发布文章。补课不追溯改旧轮得分。纯Rust的async fn/Future基础移至控制主题，保留原稳定ID；Tokio/Web补充改为72节。
