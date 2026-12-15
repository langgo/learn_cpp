# C++ 工具基础用法

按工具分别学习：先知道它负责什么，再完成最小操作，最后对照本项目的真实配置。
现有 [toolchain 综合文章](../toolchain/01-toolchain-overview.md)按工程流程组织；本系列适合逐个查工具和参数。

每篇先给工具自身的最小入口，再解释扩展与集成。有配置文件时展示完整文件；只需命令行时给出完整命令和源码上下文。
全部文章的检查结果见[逐篇审查与验证记录](REVIEW.md)。

## 文章目录

| 序号 | 文章 | 主要解决的问题 |
|---|---|---|
| 01 | [GCC 与 g++](01-gcc-and-g++.md) | 单文件、多文件、编译阶段、警告和链接 |
| 02 | [Clang 与 LLVM](02-clang-and-llvm.md) | 驱动、标准库、AppleClang 与上游 LLVM、模块条件 |
| 03 | [Make](03-make.md) | 完整单文件与多文件 Makefile、自动变量和增量规则 |
| 04 | [CMake](04-cmake.md) | 完整最小工程、目标、配置、构建与运行 |
| 05 | [Ninja](05-ninja.md) | 手写 build.ninja、分离编译、头文件依赖与 CMake 后端 |
| 06 | [Meson](06-meson.md) | 完整 meson.build、native file、库与测试 |
| 07 | [Bazel](07-bazel.md) | 完整 MODULE/BUILD/bazelrc、标签、依赖和查询 |
| 08 | [Blade](08-blade.md) | 完整 BLADE_ROOT/BUILD、目标操作和版本边界 |
| 09 | [Conan 2](09-conan.md) | 清单、profile、依赖安装、CMake 和锁文件 |
| 10 | [vcpkg](10-vcpkg.md) | manifest、baseline、triplet 和 CMake 集成 |
| 11 | [pkg-config](11-pkg-config.md) | .pc、头文件与链接参数、搜索路径 |
| 12 | [clangd](12-clangd.md) | 编译数据库、.clangd、代码诊断和模块索引 |
| 13 | [clang-format 与 clang-tidy](13-clang-format-and-clang-tidy.md) | 格式检查、静态分析和自动修改边界 |
| 14 | [LLDB 与 GDB](14-lldb-and-gdb.md) | 断点、变量、调用栈和常见调试问题 |
| 15 | [CTest](15-ctest.md) | 注册测试、退出状态、筛选和工作目录 |
| 16 | [CMake Presets 与 CPack](16-cmake-presets-and-cpack.md) | 固定 Debug/Release 入口、安装和 TGZ 包 |
| 17 | [Sanitizer 与覆盖率](17-sanitizers-and-coverage.md) | ASan、UBSan、LLVM 覆盖率与执行范围 |
| 18 | [VS Code tasks.json](18-vscode-tasks.md) | 命令、参数、变量和任务依赖 |
| 19 | [VS Code launch.json](19-vscode-launch.md) | 调试器、程序路径、工作目录和构建任务 |
| 20 | [VS Code settings.json](20-vscode-settings.md) | 扩展设置、索引、标准配置与作用范围 |

## 建议顺序

第一次使用工具链：01 或 02 → 03 → 04 → 12 → 18 → 19 → 20。
随后学习 15、16、17，建立测试与验证习惯。
接手使用其他构建工具或包管理器的工程时，再按需要阅读 05–11。

## 公共练习与命令约定

正式示例放在 [examples/toolchain-basics](../../examples/toolchain-basics/README.md)。
包含单文件 `hello.cpp`，以及同一套 `math.hpp`、`math.cpp`、`main.cpp` 和测试程序。
核心练习只有标准库依赖，源码最低需要 C++11，构建统一按 C++23 验证。
`dependencies/` 单独演示 fmt 的安装和实际消费，不参与核心练习的默认构建。
这是新写的普通头文件练习，书籍示例仍保留各自原入口。

除非文章另有说明，命令从公共练习目录执行：

```bash
# 从仓库根目录开始
cd examples/toolchain-basics
cmake --preset debug
cmake --build --preset debug --parallel 4
ctest --preset debug --output-on-failure
./build/debug/hello
```

```text
answer = 42
```

Meson 配置已放在公共练习目录；Bazel、Blade 各有独立工作区。
Conan/vcpkg 使用 `dependencies/` 中同一份完整消费程序，并采用各自的构建目录。
文章标明文件位置和命令目录，完整示例不需要从其他文章拼接配置。
VS Code 练习要把 `examples/toolchain-basics` **单独作为工作区打开**，此时 `${workspaceFolder}` 才指向练习目录。
根工作区“运行当前 Tour 示例”入口只用于两版书籍的编号程序。

## 验证范围

验证日期：2026-12-05，macOS arm64。
工具检查结果：AppleClang 21.0.0、LLVM Clang/clangd/检查工具 20.1.8、CMake/CTest/CPack 4.4.3、GNU Make 3.81。

| 内容 | 本次范围 |
|---|---|
| C++ 源码 | 使用 AppleClang 与 LLVM Clang，C++23 和常见警告；独立错误示例验证拒绝编译 |
| Make/CMake | 公共练习构建、运行、增量规则；Debug/Release Presets 与 CTest |
| Ninja | 官方 1.13.2 临时工具；单文件与多文件手写配置、增量规则、CMake Ninja 后端与 CTest |
| 其他构建工具 | Meson 1.12.1、Bazel 7.4.1、公开 Blade；单文件、多文件、支持的测试与查询 |
| 包管理与元数据 | Conan 2.35.0、vcpkg 2025-01-11/ports 2025.01.13、pkgconf 2.4.3；安装/查询与实际消费 |
| 安装和打包 | 本机安装、TGZ 生成与解压运行 |
| 代码分析与插桩 | clangd、clang-format、clang-tidy、ASan/UBSan、TSan 同步线程例子、LLVM 覆盖率 |
| 调试 | LLDB 成功加载目标并定位源码断点；进程启动未完成，实际暂停、参数与调用栈未验证 |
| VS Code | JSON 与依赖引用校验、任务实际命令；未操作 GUI 和调试适配器 |
| 不可用工具 | GNU GCC、GDB 未安装，相关链路未执行 |
| 其他平台和工具 | Windows、Linux、gcov、perf、Instruments 和编译缓存未验证 |

未执行的工具示例按官方资料和现有文章核对，并在各篇标明前提。
本次不把缺少工具的检查计为通过，也不重跑全部书籍示例。
补充工具只用于临时验证，系统 PATH 中不一定能直接调用；读者按所选工具的官方安装方法准备环境。

## 继续阅读

- [从零创建工程](../toolchain/02-project-setup-from-scratch.md)：同一个工程的六种构建方式。
- [编译、链接与 ABI](../toolchain/03-compilation-linking-and-abi.md)：`ar`、`nm`、`otool`、静态库与动态库的实验。
- [项目构建与依赖管理](../toolchain/04-build-and-dependency-management.md)：导入目标、安装导出与交叉编译。
- [工程维护与发布](../toolchain/05-project-maintenance-and-release.md)：CI、性能、缓存与分发检查。
