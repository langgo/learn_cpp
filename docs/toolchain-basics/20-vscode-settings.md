# 20 VS Code settings.json：配置编辑器与扩展

`settings.json` 保存编辑器和扩展设置。
它与构建、调试配置配合使用，但不替代 `CMakeLists.txt` 或编译参数。

## 1. 先区分四个文件

| 文件 | 负责什么 |
|---|---|
| `.vscode/settings.json` | 工作区编辑器和扩展设置 |
| `.vscode/tasks.json` | 执行命令、任务依赖 |
| `.vscode/launch.json` | 程序启动与调试 |
| `.vscode/extensions.json` | 推荐扩展，通常不会自动安装 |

VS Code 用户设置在工作区之外，作用于多个项目。
工作区设置通常覆盖用户设置，但语言专属设置、多根工作区和受控设置还有各自的优先级。
本系列的 JSON 示例不含注释；VS Code 配置本身还允许 JSON with Comments（JSONC）。

## 2. 公共练习的最小设置

将[公共练习目录](../../examples/toolchain-basics/README.md)单独作为工作区打开。
安装 CMake Tools、clangd 和 Microsoft C/C++ 扩展后，可使用：

```json
{
  "cmake.sourceDirectory": "${workspaceFolder}",
  "cmake.buildDirectory": "${workspaceFolder}/build/debug",
  "cmake.configureOnOpen": false,
  "clangd.path": "clangd",
  "clangd.arguments": ["--background-index", "--enable-config"],
  "C_Cpp.intelliSenseEngine": "disabled"
}
```

| 设置 | 用途 |
|---|---|
| `cmake.sourceDirectory` | CMake Tools 读取哪个工程 |
| `cmake.buildDirectory` | CMake Tools 使用的构建目录；启用 Presets 时以相应 Preset 为准 |
| `cmake.configureOnOpen` | 是否在打开时自动配置 |
| `clangd.path` | 语言服务器可执行文件 |
| `clangd.arguments` | 传给语言服务器的启动参数 |
| `C_Cpp.intelliSenseEngine` | 关闭另一套语言分析，仍可使用其调试功能 |

这些扩展独立工作。给 CMake Tools 配置选项，不会自动把相同选项传给你手写的 shell/Python 任务。
将 `clangd.path` 改成新版本后，检查“输出 → clangd”里的实际启动路径。

### 与任务和语言服务器配置配合

公共练习还提供以下完整 `.clangd`，指向 Debug Preset 的数据库：

```yaml
CompileFlags:
  CompilationDatabase: build/debug
```

首次使用先运行任务 `hello: build`，或在练习目录执行：

```bash
cmake --preset debug
cmake --build --preset debug --parallel 4
```

再检查 clangd 输出中是否加载 `build/debug/compile_commands.json`。
推荐扩展的完整 `.vscode/extensions.json`：

```json
{
  "recommendations": [
    "llvm-vs-code-extensions.vscode-clangd",
    "ms-vscode.cmake-tools",
    "ms-vscode.cpptools"
  ]
}
```

推荐列表不会安装编译器、CMake 或语言服务器二进制；这些工具应另行准备。

## 3. 编译标准写在哪里

| 位置 | 实际作用 |
|---|---|
| `target_compile_features(... cxx_std_23)` | CMake 构建要求 |
| 命令行 `-std=c++23` | 本次编译的语言模式 |
| 编译数据库 | 把真实编译参数提供给 clangd |
| `.clangd` 的 `CompileFlags` | 调整 clangd 使用的编译命令 |
| `clangd.fallbackFlags` | 没有合适编译命令时的后备参数 |

只改编辑器中的标准，不能让实际构建自动使用该标准。
优先让 clangd 读取由构建系统生成的数据库，再处理必要的编辑器差异。

## 4. 文件关联与排除目录

以下是可合并到设置对象的字段片段：

```json
{
  "files.associations": { "*.cppm": "cpp" },
  "files.watcherExclude": { "**/.agents/**": true },
  "search.exclude": { "**/.agents/**": true }
}
```

文件关联让 `.cppm` 按 C++ 显示；它不会自动生成模块 BMI。
排除 watcher 减少编辑器监控，排除搜索减少检索噪声。
这些设置不等于 Git 忽略；仍需 `.gitignore` 中的 `.agents/` 规则。

## 5. 本项目现有设置

根 [settings.json](../../.vscode/settings.json)将 CMake Tools 指向第三版工程，使用 LLVM 20 的 clangd。
任务文件与运行脚本另有自身的编译器和 SDK 参数。
修改 CMake Tools 的 `cmake.configureSettings`，不会同步修改脚本内的硬编码参数。

第一版的 `.clangd` 还额外添加 `-std=c++23` 等分析参数。
第一版书籍仍以 C++11 为背景；实际构建和本机验证统一采用 C++23。
标准背景、构建模式和编辑器模式需要分别判断。

## 6. 常见错误

| 现象 | 检查 |
|---|---|
| 设置显示“未知配置” | 提供该设置的扩展是否安装，版本是否支持 |
| 终端能找到 clangd，扩展不能 | VS Code 的 PATH，必要时使用真实绝对路径 |
| 同一行出现两份诊断 | 是否同时启用了 clangd 与 Microsoft IntelliSense |
| 修改编译设置后构建仍旧 | 真正运行的是 CMake Tools、任务还是脚本；各自参数在哪里 |
| 打开子目录后配置失效 | `.vscode` 属于当前工作区，根目录配置不会自动成为子工作区配置 |

本次验证了文件格式和配置引用，没有通过 GUI 验证扩展安装或所有设置生效情况。

参考：[VS Code 设置](https://code.visualstudio.com/docs/configure/settings) · [CMake Tools 设置](https://github.com/microsoft/vscode-cmake-tools/blob/main/docs/cmake-settings.md) · [clangd 配置](https://clangd.llvm.org/config)。
