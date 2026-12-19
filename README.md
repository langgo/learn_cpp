# 现代 C++ 学习

以学习文档和可运行示例组织内容。
文字简洁，代码说明具体规则与边界。

| 内容 | 入口 | 标准背景 |
|---|---|---|
| 第三版学习笔记 | [A Tour of C++，第三版](a-tour-of-cpp-3rd-edition/README.md) | C++20，部分 C++23 |
| C++26 互动教学 | [课程入口与学习路线](cpp26-interactive/README.md) | 从第一个程序开始，分步讲解、编辑和运行示例 |
| NumPy 互动教学 | [课程入口与学习路线](numpy-interactive/README.md) | 从第一个数组开始，在本机浏览器运行 Python 和 NumPy |
| PyTorch 互动教学 | [课程入口与学习路线](pytorch-interactive/README.md) | 从第一个张量到训练、验证和推理，在网页编辑并由本机 PyTorch 执行 |
| Rust 互动教学 | [课程入口与学习路线](rust-interactive/README.md) | 零基础 Rust 2024，15章943节，从语言与标准库到CLI、线程、Tokio与有状态Axum服务 |
| Go 互动教学 | [零基础课程与学习路线](golang-interactive/README.md) | 从变量、函数和集合到并发、JSON HTTP 与测试，在网页编辑并由本机 Go 执行 |
| 创建交互式教程 | [教程创作 Skill](skills/creating-interactive-tutorials/SKILL.md) | 复用教学方法、独立出题协议、课件快照与连续满分校验工具 |
| 第一版学习笔记 | [A Tour of C++，第一版](a-tour-of-cpp-1st-edition/README.md) | C++11 |
| 参考书籍 | [book](book/README.md) | 按版本标识 |
| 工具链与工程实践 | [五章完整教程](docs/toolchain/README.md) | 编译链接、包管理、构建与维护 |
| 从零创建工程 | [02 从零创建工程](docs/toolchain/02-project-setup-from-scratch.md) | 直接编译、Make、CMake、Meson、Bazel、Blade |
| 工具基础用法 | [按工具阅读的 20 篇入门文章](docs/toolchain-basics/README.md) | 编译器、构建、依赖、诊断与 VS Code 配置 |
| 工具练习 | [公共源码与配置](examples/toolchain-basics/README.md) | 独立编译、Make/CMake、测试与调试 |
| 语言基础补充 | [独立代码示例](examples/language-basics/README.md) | 运算符重载、流读取与条件转换 |
| 异常处理专题 | [try、catch、throw 与标准异常](docs/exception-handling.md) | 标准异常、资源释放、重新抛出与错误结果 |
| 值与结果类型 | [optional、expected、variant 及相关类型](docs/optional-expected-variant.md) | 无值、错误、多种类型、所有权与借用 |
| 函数声明专题 | [入门讲解](docs/function-suffixes.md) / [完整参考](docs/function-suffixes-reference.md) | const、引用资格、noexcept、override、requires 等 |
| 按值传参与移动 | [用 Samples 看形参和成员的构造](docs/value-parameters-and-move.md) | 左值复制、右值移动、std::move 与存储接管 |

第一次写 C++，从互动教程的「基础起步」开始。按参考书复习现代 C++ 时，可以从第三版学习笔记开始，再用第一版对照旧标准的写法。

第三版的完整小节与示例见[目录](a-tour-of-cpp-3rd-edition/CONTENTS.md)。
各版的构建方法写在自己的 README 中。

## VS Code

用 VS Code 打开项目根目录。
工作区推荐 `clangd`、CMake Tools、Microsoft C/C++ 和 Tasks Shell Input。
补全与跳转由 clangd 提供；Microsoft C/C++ 提供运行按钮和调试功能。

### 构建并运行当前示例

1. 打开任一版本 `examples/` 下带 `main()` 的编号 `.cpp` 文件。
2. 点编辑器右上角 `▶` 旁的下拉箭头，选择 **Run C/C++ File**。

运行按钮和「终端 → 运行任务 → C++: build active example」共用同一个构建任务。两者都让 CMake 构建当前示例及其依赖，产物写入相同的 `build/`。运行按钮通过 Tasks Shell Input 读取构建记录，直接启动其中记录的可执行文件。
例如，第三版 `01_01_procedural_array_sum.cpp` 运行后输出 `sum = 6`。
也可在「运行和调试」面板选择同一配置，再按 `Control+F5` 运行。
`.cppm` 和需要作为多文件目标运行的辅助源码不支持此入口。

### 准备代码索引和批量构建

首次打开或 CMake 配置变化后，按 `Command+Shift+P` 打开命令面板。
输入 `Tasks: Run Task`，中文界面可输入 `任务: 运行任务`。
然后选择：

```text
Terminal → Run Task → C++: prepare IntelliSense
```

该任务会完成以下操作：

- 为第一版生成 148 条编译命令。
- 为第三版生成 277 条编译命令。
- 编译 `std`、`std.compat`、具名模块和头文件单元的 BMI。
- 将构建与索引产物写入各版 `CMakeLists.txt` 同级的 `build/`。

任务结束后，再按 `Command+Shift+P` 打开命令面板。
输入并执行 `clangd: Restart language server`。

常用任务：

| 操作 | VS Code 任务 |
|---|---|
| 准备补全与跳转 | `C++: prepare IntelliSense` |
| 构建当前示例 | `C++: build active example` |
| 构建两版全部示例 | `C++: build all editions` |
| 运行两版全部测试 | `C++: test all editions` |

`Command+Shift+B` 默认只构建当前示例，不运行。批量构建请从任务列表选择 `C++: build all editions`。
第一版使用系统 AppleClang。
第三版使用 LLVM 20 和匹配的 libc++ 标准库模块，工具路径见 [.vscode/settings.json](.vscode/settings.json)。
