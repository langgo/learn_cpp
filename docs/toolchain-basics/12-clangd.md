# 12 clangd：让补全与真实编译参数一致

clangd 是语言服务器，通过 LSP 为编辑器提供补全、跳转和诊断。
它分析代码，不代替构建器完成链接和运行。

## 1. 先生成编译数据库

最小接入需要源文件、生成编译命令的构建配置，以及 `.clangd`：

```text
examples/toolchain-basics/
  src/main.cpp
  include/math.hpp
  CMakeLists.txt
  CMakePresets.json
  .clangd
  build/debug/compile_commands.json  # 配置后生成
```

从仓库根目录先执行 `cd examples/toolchain-basics`。
`.clangd` 是本例手写的工具配置；`compile_commands.json` 应由实际构建生成，下面的占位数据只用于解释结构。

在[公共练习目录](../../examples/toolchain-basics/README.md)执行：

```bash
cmake --preset debug
cmake --build --preset debug --parallel 4
```

Preset 开启 `CMAKE_EXPORT_COMPILE_COMMANDS`。
CMake 的 Make/Ninja 生成器会写出 `build/debug/compile_commands.json`。
它记录每个翻译单元的工作目录、文件与命令参数。

以下只说明数据结构，路径是占位内容，不要直接保存为真实数据库：

```json
[
  {
    "directory": "/absolute/project/build/debug",
    "file": "/absolute/project/src/main.cpp",
    "arguments": ["clang++", "-std=c++23", "-I/absolute/project/include", "-c", "/absolute/project/src/main.cpp"]
  }
]
```

真实记录中的 `-I`、宏、标准和模块路径比单独写一个 `-std` 更重要。

## 2. 告诉 clangd 去哪里找

公共练习根目录已经提供 `.clangd`：

```yaml
CompileFlags:
  CompilationDatabase: build/debug
```

该相对路径以配置文件所在目录为基准。
构建目录改变时需要同步修改，或采用对应编辑器配置。

## 3. 在命令行检查一个文件

```bash
clangd --version
clangd --check=src/main.cpp --compile-commands-dir=build/debug
```

日志应能显示加载的数据库、使用的编译命令和诊断结果。
本机实际使用 LLVM 20 的 clangd 检查公共 `src/main.cpp`，结果为零错误。
这项检查不覆盖编辑器界面或整个工程。

## 4. VS Code 最小接入

安装 clangd 扩展。若同时安装 Microsoft C/C++ 扩展，用以下工作区设置让 clangd 负责语言分析：

```json
{
  "clangd.path": "clangd",
  "clangd.arguments": ["--background-index", "--enable-config"],
  "C_Cpp.intelliSenseEngine": "disabled"
}
```

`clangd.path` 选择语言服务器程序，不选择编译器。
Microsoft C/C++ 扩展仍可提供调试功能。
参数变化后执行 `clangd: Restart language server`，路径变化时可重新加载窗口并检查输出日志。

## 5. 本项目为什么有两份数据库

| 工程 | clangd 实际读取 |
|---|---|
| 第一版 | `a-tour-of-cpp-1st-edition/build/compile_commands.json` |
| 第三版 | `a-tour-of-cpp-3rd-edition/build/clangd/compile_commands.json` |

路径分别写在两版的 `.clangd` 中。
第三版的模块示例使用自定义 CMake 编译命令，不能自动完整进入 CMake 的编译数据库。
[生成脚本](../../.vscode/generate_compile_commands.py)补充这些记录；[CMake](../../a-tour-of-cpp-3rd-edition/CMakeLists.txt)仍负责真实模块构建。

本项目任务 `C++: prepare IntelliSense` 会配置两版、补充第三版数据库并构建模块接口。
数据库里写了 `.pcm` 路径，不代表这个 `.pcm` 已生成。

## 6. 常见错误

| 现象 | 检查 |
|---|---|
| 找不到项目头文件 | 是否加载此文件的正确数据库记录，包含目录是否存在 |
| 编辑器标准与构建不一致 | 检查真实编译命令和 `.clangd` 的 `Add`；不要只看 fallback flags |
| `import std;` 有红线 | BMI 是否存在、clangd 与生成 BMI 的工具链是否匹配 |
| 换了构建目录仍报旧错 | 数据库搜索路径和语言服务器缓存 |

`clangd.fallbackFlags` 只服务于没有合适编译命令的情况，不会修正数据库中的错误参数。
项目配置中的 `--query-driver` 允许 clangd 查询列出的驱动以获知系统头文件布局；应限制到可信编译器。

参考：[编译命令](https://clangd.llvm.org/design/compile-commands) · [配置](https://clangd.llvm.org/config) · [编辑器安装](https://clangd.llvm.org/installation)。
