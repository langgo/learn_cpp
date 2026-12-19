# Rust 书籍与教程资料

2026-12-15 检索并从官方站点、作者站点及公开项目下载。供本仓库 Rust 教程本地参考。完整下载、网页目录、商业样章和未取得资料分别标注。

## PDF

| 资料 | 内容 | 页数 | 本地文件 |
|---|---|---:|---|
| Rust 程序设计语言 简体中文版 | kaisery/trpl-zh-cn 提供的完整社区译本 | 566 | [完整 PDF](book-zh.pdf) |
| Comprehensive Rust | Google 官方课程简体中文版，标题页作者 Martin Geisler | 369 | [完整 PDF](comprehensive-rust-zh.pdf) |
| Rust 语言圣经 | sunface 项目发布的 2026-11-23 中文版，供本地阅读 | 1103 | [完整 PDF](rust-course-zh.pdf) |
| Zero To Production In Rust | 作者公开提供的样章，含目录、起步及首个 Web 接口与集成测试 | 59 | [公开样章 PDF](zero-to-production-sample.pdf) |

页数用 pypdf 读取实际下载文件。中文版本的语言与接口结论需对照当前英文官方资料。

## 完整 HTML 正文快照

来自各项目的 print.html。文件保留下载时正文；样式、图片及网页内部跳转可能引用原站资源。原站地址可从下载清单回查。

| 资料 | 本地文件 |
|---|---|
| The Rust Programming Language | [英文全文](book.html) / [社区中文全文](book-zh-print.html) |
| Rust by Example | [全文](rust-by-example.html) |
| The Rust Reference | [全文](reference.html) |
| The Cargo Book | [全文](cargo.html) |
| The rustdoc Book | [全文](rustdoc.html) |
| The Rust Edition Guide | [全文](edition-guide.html) |
| Asynchronous Programming in Rust | [全文](async-book.html) |
| The Rustonomicon | [全文](nomicon.html) |
| The Embedded Rust Book | [全文](embedded.html) |
| Comprehensive Rust | [英文全文](comprehensive-rust.html) |
| 100 Exercises To Learn Rust | [全文](100-exercises.html) |
| Effective Rust | [全文](effective-rust.html) |
| Rust Design Patterns | [全文](design-patterns.html) |
| Learning Rust With Entirely Too Many Linked Lists | [全文](linked-lists.html) |
| Rust API Guidelines | [全文](rust-api-guidelines.html) |
| The Rust Performance Book | [全文](rust-performance-book.html) |
| The Little Book of Rust Macros | [全文](little-book-macros.html) |
| Command Line Applications in Rust | [全文](command-line-apps.html) |
| Rust and WebAssembly | [全文](rust-wasm.html) |

## 部分章节、练习与目录

| 资料 | 已取得内容 |
|---|---|
| Rust Atomics and Locks | [目录](atomics-locks.html)及九章：[并发基础](atomics-basics.html)、[原子操作](atomics-atomics.html)、[内存排序](atomics-memory-ordering.html)、[自旋锁](atomics-building-spinlock.html)、[通道](atomics-building-channels.html)、[Arc](atomics-building-arc.html)、[处理器](atomics-hardware.html)、[系统原语](atomics-os-primitives.html)、[锁实现](atomics-building-locks.html) |
| Rustlings | [练习索引](rustlings.html)、[move](rustlings-move.html)、[Option](rustlings-option.html)、[错误](rustlings-errors.html)、[迭代器](rustlings-iterators.html)、[线程](rustlings-threads.html) |
| Command-Line Rust | [仓库入口](command-line-rust.html)、[echor 测试](command-line-tests.html) |
| 100 Exercises To Learn Rust | [trait 起始题及测试](100-exercises-ticket.html) |
| Tokio | [教程入口](tokio-tutorial.html)、[任务](tokio-spawning.html)、[共享状态](tokio-shared-state.html)、[通道](tokio-channels.html)、[select](tokio-select.html)、[测试](tokio-testing.html) |
| Axum | [文档](axum-docs.html)、[官方 testing 示例源码](axum-testing-example.html)、[官方 todos 示例源码](axum-todos-example.html) |
| Serde / serde_json | [derive](serde.html) / [serde_json 文档](serde-json.html) |
| Tower / Reqwest | [Tower 文档](tower-docs.html) / [Reqwest 文档](reqwest-docs.html) |
| Brown 交互式 Rust Book / Exercism / Rust Adventure | [Brown 入口](brown-interactive-book.html)、[交互与测验机制](brown-interactive-intro.html)、[引用与借用章节](brown-interactive-borrowing.html) / [Exercism 概念入口](exercism.html) / [Rust Adventure 入口](rust-adventure.html) |
| Rust Cookbook | [目录](rust-cookbook.html) |
| Rust for Rustaceans / Rust in Action / Zero To Production In Rust | [作者勘误页](rust-for-rustaceans-author.html) / [作者介绍页](rust-in-action.html) / [作者介绍页](zero-to-production.html) |

## 下载与阅读记录

[downloads.json](downloads.json) 保存每次实际请求、最终 URL、本地路径、文件大小、SHA-256 和失败原因。[课程来源记录](../../rust-interactive/SOURCES.md)写明哪些章节已读、哪些只是候选，以及课程中的实际用途。

已从原项目取得 [Rust Book MIT](license-book.html)、[Comprehensive Rust Apache-2.0](license-comprehensive.html)、[Rustlings MIT](license-rustlings.html) 和[中文译本 MIT](license-book-zh.html)文本。其他资料的再分发条件按原项目核对。

《Rust 语言圣经》PDF 来自作者提供的公开下载链接。项目说明采用 No License，允许阅读与 fork，修改后重新分发需联系作者。下载入口和版权说明见 [作者 README 快照](rust-course-zh-author.txt)。

商业整书没有取得。Zero To Production 的作者样章已取得；其他出版社样章请求返回 403 的未记作成功下载。
