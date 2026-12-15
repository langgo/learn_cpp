# 附录：learn_cpp 工作区实现

本附录说明仓库特有配置，作为[通用教程](README.md)之外的案例。
安装路径与工具版本是本机快照，不能直接作为其他机器的默认配置。

## 1. 本仓库的双编译器与模块入口

本项目的两版书有不同的语言标准背景，但示例工程都按 C++23 构建。以下是当前 **macOS 工作区任务**的配置，不是所有 macOS 项目的默认值。

| 路径 | 实际选择 |
|---|---|
| 第一版构建 | `/usr/bin/clang++`，即系统 AppleClang，使用文本头文件 |
| 第三版构建 | `/opt/homebrew/opt/llvm@20/bin/clang++`；`std` 模块后端使用同一安装中的官方 libc++ 模块接口、指定的 macOS SDK 和部署目标 |
| 两版的 VS Code 编辑 | `/opt/homebrew/opt/llvm@20/bin/clangd`；两版分别读取各自的编译数据库 |
| 构建执行器 | 当前构建目录使用 `Unix Makefiles`；`cmake --build` 实际调用 Make |

这台机器的系统编译器显示 Apple clang `21.0.0`；Homebrew 的 `clang++` 和 `clangd` 均显示 `20.1.8`。Apple 和上游用各自的发行与版本体系，不能把两个版本号当成模块二进制兼容承诺。

```text
构建任务：run_active_example.py → cmake --build → 可执行文件与启动记录
启动配置：launch.json 的 inputs → 读取已有启动记录 → 程序路径与工作目录

编译路径：libc++ 的 std.cppm → std.pcm（供编译器读取）→ std.o（供链接）
         01_01_procedural_array_sum.cpp + std.pcm → 编译，再与模块对象等链接

编辑路径：CMake 数据库 + 模块编译参数 → 完整数据库 → clangd 读取源码和 std.pcm
```

第三版的主要示例保留原书的 `import std;`。前置模块编译生成的 BMI 在 Clang 中通常是 `.pcm`；它不是平台无关的头文件，也不能拿来代替链接用的 `.o`。需要 `assert` 等宏时仍要 `#include <cassert>`，因为具名模块不导出宏。

本项目的 [VS Code 任务](../../.vscode/tasks.json) 为两版 CMake 都开启了导出，并把 `-B` 指向各版 `CMakeLists.txt` 同级的 `build/`。下表路径相对于各版目录。

| 工程 | 谁生成、写到哪里 | clangd 读哪份 |
|---|---|---|
| 第一版 | CMake → `build/compile_commands.json` | [`.clangd`](../../a-tour-of-cpp-1st-edition/.clangd) 直接指向 CMake 的输出目录 |
| 第三版 | CMake → `build/compile_commands.json`， [项目脚本](../../.vscode/generate_compile_commands.py) → `build/clangd/compile_commands.json` | [`.clangd`](../../a-tour-of-cpp-3rd-edition/.clangd) 指向脚本的输出目录 |

第三版的模块示例用 `add_custom_command()` 构建，这些自定义编译命令不会自动进入 CMake 的数据库。脚本读取原始数据库，补齐模块示例的编译参数，再写出独立的一份。它只写记录；模块本身仍由 [第三版 CMake](../../a-tour-of-cpp-3rd-edition/CMakeLists.txt) 构建。

运行按钮根据当前打开的文件构建对应的 CMake 目标。第一版和第三版普通示例生成到各自的 `build/`，第三版模块示例生成到 `build/modules/bin/`。构建脚本把 CTest 注册的程序路径和工作目录写入第三版 `build/.vscode/` 下的构建记录。Tasks Shell Input 读取这两个绝对路径并传给 VS Code 启动配置。

```bash
# 从本仓库根目录执行，先准备当前文件的构建与启动记录
python3 .vscode/run_active_example.py --workspace . \
  --source a-tour-of-cpp-3rd-edition/examples/01_basics/01_01_procedural_array_sum.cpp --prepare-launch
./a-tour-of-cpp-3rd-edition/build/modules/bin/01_01_procedural_array_sum
```

```text
sum = 6
```

项目也有[显式头文件兼容构建](../../a-tour-of-cpp-3rd-edition/README.md#标准头文件兼容构建)。它编译的是构建目录里的兼容副本，不会把正式源码里的 `import std;` 替换掉，也不等同于已经验证了标准库模块。


## 2. 构建任务与启动记录

`.vscode/run_active_example.py` 的 `--prepare-launch` 模式负责构建，并根据 CTest 信息写入程序路径与工作目录。
`--launch-path` 模式只读取已有记录，不自动构建。首次使用或当前文件尚无记录时，先执行构建任务。

本例保留原书的 `import std;`，不会为了绕过工具支持而改写正式源码。
验证时可以直接执行绑定的命令、检查路径和运行输出；这些结果不证明 VS Code GUI 的变量解析时序。
本轮实际验证范围见[验证记录](VALIDATION.md)。
