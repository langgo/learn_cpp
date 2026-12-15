# 19 VS Code launch.json：启动程序并调试

`launch.json` 定义调试会话：启动哪个程序、在哪个目录运行、使用什么调试适配器。
调试前可以通过 `preLaunchTask` 触发构建。

## 1. 最小 macOS 配置

将[公共练习目录](../../examples/toolchain-basics/README.md)单独作为工作区打开，并安装 Microsoft C/C++ 扩展。
练习提供如下完整配置，配合 `hello: build` 任务使用：

```json
{
  "version": "0.2.0",
  "configurations": [
    {
      "name": "hello: debug (macOS)",
      "type": "cppdbg",
      "request": "launch",
      "program": "${workspaceFolder}/build/debug/hello",
      "cwd": "${workspaceFolder}",
      "args": [],
      "stopAtEntry": false,
      "MIMode": "lldb",
      "externalConsole": false,
      "preLaunchTask": "hello: build"
    }
  ]
}
```

在 `src/math.cpp` 的返回语句设置断点。
打开“运行和调试”，选择该配置，按 `F5`。
暂停后查看参数 `value`，继续执行后程序输出 `answer = 42`。
`Control+F5` 通常用于不调试运行；具体快捷键以当前平台和键位设置为准。

本次校验了配置和构建任务，LLDB 命令行成功加载目标并定位源码断点，但进程启动未完成。
未验证 VS Code GUI/调试适配器的完整启动。

## 2. 关键字段

| 字段 | 用途 |
|---|---|
| `name` | 调试配置的显示名称 |
| `type` | 调试适配器类型，`cppdbg` 来自 Microsoft C/C++ |
| `request` | `launch` 启动程序；`attach` 连接已有进程 |
| `program` | 构建产物路径，不能写 `.cpp` 源文件 |
| `cwd` | 程序运行时工作目录，影响相对文件路径 |
| `args` | 程序参数，不是编译参数 |
| `preLaunchTask` | 启动前执行的任务 label |
| `MIMode` | 该适配器使用的 GDB/LLDB 模式 |
| `stopAtEntry` | 是否在入口暂停 |

任务的 `options.cwd` 是构建命令目录；这里的 `cwd` 是被调试程序的运行目录。
两者可以不同。

## 3. Linux 和 Windows 差异

Linux 安装 GDB 和 Microsoft C/C++ 扩展后，将以下完整配置保存为 `.vscode/launch.json`。
项目提供 [launch-linux.json](../../examples/toolchain-basics/.vscode/launch-linux.json) 供复制；这个备用文件名不会自动成为 VS Code 启动配置。

```json
{
  "version": "0.2.0",
  "configurations": [
    {
      "name": "hello: debug (Linux)",
      "type": "cppdbg",
      "request": "launch",
      "program": "${workspaceFolder}/build/debug/hello",
      "cwd": "${workspaceFolder}",
      "args": [],
      "stopAtEntry": false,
      "MIMode": "gdb",
      "miDebuggerPath": "/usr/bin/gdb",
      "externalConsole": false,
      "preLaunchTask": "hello: build"
    }
  ]
}
```

`/usr/bin/gdb` 应与实际安装路径一致。

Windows 的 MSVC 调试通常使用 `cppvsdbg`，程序后缀为 `.exe`。
Visual Studio 多配置构建的产物还常位于 `build/Debug/`。
本次未验证 Linux、Windows 配置。

## 4. 为什么不能总按当前文件名猜程序路径

一个源码文件可能属于库，也可能属于多文件目标。
程序名和目录由构建系统决定，不一定等于源码名。
模块构建还可能使用额外产物目录。

公共练习目标固定叫 `hello`，因此使用固定路径。
书籍根配置面对多个目标，使用构建结果确定路径。

## 5. 本项目的动态启动记录

根 [launch.json](../../.vscode/launch.json)配置为：

```json
{
  "program": "${input:tourExecutable}",
  "cwd": "${input:tourWorkingDirectory}",
  "preLaunchTask": "C++: build active example"
}
```

这是根配置的字段片段。两个 input 由 Tasks Shell Input 扩展的 `shellCommand.execute` 调用脚本读取。
[run_active_example.py](../../.vscode/run_active_example.py)有两种相关模式：构建任务用 `--prepare-launch` 构建并写记录；inputs 用 `--launch-path` 读取已存在的记录。

```text
构建任务 → CMake 构建 → CTest JSON → 启动记录
启动配置 → inputs 读取已有记录 → 程序路径和工作目录
```

读取模式不会自动构建。初次使用或缺少当前文件记录时，先手动执行 `C++: build active example`。
这里描述配置与脚本之间的数据依赖；VS Code 的变量解析和 `preLaunchTask` 完整时序未通过 GUI 验证。

即使运行的是第一版示例，启动记录也集中保存在第三版 `build/.vscode/active/` 下，实际程序仍位于它所属版本的构建目录。
根配置依赖 Microsoft C/C++ 和 Tasks Shell Input，单装 clangd 不足以提供这个调试入口。

## 6. 常见错误

| 现象 | 检查 |
|---|---|
| `program ... does not exist` | 是否构建成功，配置类型、程序后缀和路径是否正确 |
| 断点为空心或不命中 | 调试信息、源码与二进制版本、实际执行路径 |
| 找不到 `cppdbg` | Microsoft C/C++ 扩展是否安装并启用 |
| 找不到 `shellCommand.execute` | 根工程所需 Tasks Shell Input 扩展是否安装 |
| 读不到启动记录 | 当前文件是否有本次成功构建记录，脚本是否支持它 |

参考：[VS Code C++ 调试](https://code.visualstudio.com/docs/cpp/cpp-debug) · [launch.json 字段](https://code.visualstudio.com/docs/cpp/launch-json-reference)。
