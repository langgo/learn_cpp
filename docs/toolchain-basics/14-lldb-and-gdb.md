# 14 LLDB 与 GDB：断点、变量和调用栈

调试器启动或连接进程，在暂停时读取变量和调用栈。
先用带调试信息的程序练习，再观察优化构建的差异。
以下从仓库根目录先执行 `cd examples/toolchain-basics`，构建与调试均在公共练习目录完成。

## 1. 编译一个调试程序

在[公共练习目录](../../examples/toolchain-basics/README.md)运行：

```bash
mkdir -p build/debugger
clang++ -std=c++23 -Wall -Wextra -Wpedantic -g -O0 -Iinclude \
  src/main.cpp src/math.cpp -o build/debugger/hello
```

`-g` 生成调试信息，`-O0` 方便观察源级变量。
仅有 `-g` 不会自动关闭优化。

## 2. 用 LLDB 调试

启动：

```bash
lldb -- ./build/debugger/hello
```

进入 LLDB 提示符后依次输入：

```text
breakpoint set --name add_one
run
frame variable value
bt
next
continue
quit
```

程序在 `add_one()` 暂停时，参数 `value` 为 `41`。
`bt` 显示当前调用栈；继续执行后程序输出 `answer = 42`。
栈地址、帧编号和调试器文字因平台而异。

以上描述该练习的预期调试行为。本机 LLDB 已成功加载目标并定位源码断点，但 `run` 阶段未完成，随后停止验证进程。
本次未实际核验暂停后的变量、调用栈和继续执行；程序输出已通过直接运行验证。

| 命令 | 用途 |
|---|---|
| `breakpoint set --file math.cpp --line 5` | 按文件和行设置断点；行号应与当前源码对应 |
| `next` | 执行下一条源级语句，通常不进入函数 |
| `step` | 进入函数 |
| `finish` | 运行到当前函数返回 |
| `frame variable` | 读取当前帧变量 |
| `frame select 1` | 切换栈帧 |
| `continue` | 恢复执行 |

变量只能在相应作用域与执行位置观察。
表达式求值可能执行函数；只想读取值时优先用 `frame variable`。

## 3. 对应的 GDB 操作

本机未安装 GDB，以下是受支持平台上使用 GDB 的参考操作。

```bash
gdb --args ./build/debugger/hello
```

```text
break add_one
run
print value
backtrace
next
continue
quit
```

| 操作 | LLDB | GDB |
|---|---|---|
| 函数断点 | `breakpoint set --name add_one` | `break add_one` |
| 看参数 | `frame variable value` | `print value` |
| 看调用栈 | `bt` | `backtrace` / `bt` |
| 进入函数 | `step` | `step` |
| 切换帧 | `frame select 1` | `frame 1` |

attach 调试与进程启动调试是两种入口，权限、进程状态和配置各有要求。
初学练习先使用自己启动的程序。

## 4. 保存原生命令文件

调试器可以直接交互使用，不要求 CMake 或 VS Code 配置。
需要重复操作时，公共练习提供 `debugger/lldb.commands`：

```text
breakpoint set --name add_one
run
frame variable value
bt
continue
```

完成第 1 节编译后，可以在公共练习目录加载文件：

```bash
lldb --source debugger/lldb.commands -- ./build/debugger/hello
```

GDB 对应的 `debugger/gdb.commands`：

```text
break add_one
run
print value
backtrace
continue
```

```bash
gdb -x debugger/gdb.commands --args ./build/debugger/hello
```

两份文件包含会实际启动程序的 `run`，仅用于本例。
本机 GDB 未安装，LLDB 的运行阶段此前未完成；命令文件的完整调试会话未验证，不作为通过记录。

## 5. 常见错误

| 现象 | 检查 |
|---|---|
| 断点不命中 | 源码是否对应当前程序，函数是否实际执行，是否重建 |
| 看不到局部变量 | 变量是否在当前作用域，是否被优化移除 |
| 程序立刻退出，无法看栈 | 先在函数或源码行设置断点，再 `run` |
| 找不到数据文件 | 调试工作目录与命令行运行是否一致 |
| 无法启动或连接进程 | 操作系统调试权限、签名或容器限制 |

## 本项目中的位置

根 [launch.json](../../.vscode/launch.json)使用 Microsoft C/C++ 的 `cppdbg` 适配器和 LLDB 模式。
先由构建任务准备程序，再读取对应可执行文件和 CTest 工作目录。
`launch.json` 如何连接任务见[调试配置](19-vscode-launch.md)。

参考：[LLDB 教程](https://lldb.llvm.org/use/tutorial.html) · [LLDB/GDB 命令对照](https://lldb.llvm.org/use/map.html) · [GDB 手册](https://sourceware.org/gdb/current/onlinedocs/gdb/)。
