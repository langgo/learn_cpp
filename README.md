# 现代 C++ 学习

以学习文档和可运行示例组织内容。
文字简洁，代码说明具体规则与边界。

| 内容 | 入口 | 标准背景 |
|---|---|---|
| 第三版学习笔记 | [A Tour of C++，第三版](a-tour-of-cpp-3rd-edition/README.md) | C++20，部分 C++23 |
| 第一版学习笔记 | [A Tour of C++，第一版](a-tour-of-cpp-1st-edition/README.md) | C++11 |
| 参考书籍 | [book](book/README.md) | 按版本标识 |

重新学习现代 C++，从第三版开始。
第一版可用于对照旧标准和历史写法。

第三版的完整小节与示例见[目录](a-tour-of-cpp-3rd-edition/CONTENTS.md)。
各版的构建方法写在自己的 README 中。

## VS Code

用 VS Code 打开项目根目录。
工作区推荐 `clangd` 和 CMake Tools，两项扩展已写入推荐列表。
Microsoft C/C++ 扩展的 IntelliSense 已关闭，避免产生两套诊断。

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
- 将构建与索引产物写入各版 `.agents/vscode/`。

任务结束后，再按 `Command+Shift+P` 打开命令面板。
输入并执行 `clangd: Restart language server`。

常用任务：

| 操作 | VS Code 任务 |
|---|---|
| 准备补全与跳转 | `C++: prepare IntelliSense` |
| 构建两版全部示例 | `C++: build all editions` |
| 运行两版全部测试 | `C++: test all editions` |

默认构建任务是 `C++: build all editions`，可用 `Command+Shift+B` 执行。
第一版使用系统 AppleClang。
第三版使用 LLVM 20 和匹配的 libc++ 标准库模块，工具路径见 [.vscode/settings.json](.vscode/settings.json)。
