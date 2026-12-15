# 工具基础用法练习

对应 [工具基础用法系列](../../docs/toolchain-basics/README.md)。
核心练习只使用标准库，源码最低需要 C++11，构建配置统一按 C++23 验证。
`dependencies/` 是包管理专用练习，实际调用 fmt；它有自己的依赖清单和构建目录。

| 文件 | 用途 |
|---|---|
| `hello.cpp` | 单文件编译，输出 `hello` |
| `include/math.hpp`、`src/math.cpp` | 声明与实现分离的 `add_one()` |
| `src/main.cpp` | 调用库，输出 `answer = 42` |
| `src/test_math.cpp` | 以退出状态检查两个确定的返回值 |
| `thread_sanitizer.cpp` | C++11 线程同步与 TSan 的独立入口 |
| `Makefile` | 手写增量构建和头文件依赖 |
| `Makefile.single` | Make 的完整单文件配置 |
| `cmake-minimal/` | 只有源码和 CMakeLists.txt 的最小工程 |
| `build.ninja` | Ninja 单文件编译与链接 |
| `build-multi.ninja` | Ninja 多文件分离编译、链接和头文件依赖 |
| `CMakeLists.txt` | 库、程序、测试、安装和 TGZ 打包 |
| `CMakePresets.json` | Debug、Release 两套配置 |
| `meson-minimal/`、`meson.build` | Meson 单文件与多文件配置 |
| `meson-macos.ini` | 明确选择 Apple 编译器、ar 和 ranlib |
| `bazel/` | MODULE、BUILD、bazelrc、固定版本与 multi 包 |
| `blade/` | 独立 BLADE_ROOT、BUILD 与多文件目标 |
| `dependencies/` | Conan/vcpkg 清单、profile 与完整 fmt 消费程序 |
| `pkgconfig/` | hello_math.pc 与完整 CMake 消费者 |
| `.clang-format`、`.clang-tidy` | 原生格式和静态检查配置 |
| `debugger/` | LLDB/GDB 原生命令文件 |
| `.vscode/`、`.clangd` | 独立打开本目录时使用的编辑器练习配置 |

从仓库根目录进入本目录：

```bash
cd examples/toolchain-basics
cmake --preset debug
cmake --build --preset debug --parallel 4
ctest --preset debug --output-on-failure
./build/debug/hello
```

```text
answer = 42
```

仅使用 Make：

```bash
make CXX=clang++ run
```

从最简单的单文件配置开始，可以执行：

```bash
make -f Makefile.single run
cmake -S cmake-minimal -B build/cmake-minimal -G 'Unix Makefiles'
cmake --build build/cmake-minimal
./build/cmake-minimal/hello
```

这两个单文件程序都输出 `hello`。

使用 Ninja 的手写配置，需要先准备 `ninja` 和 `clang++`：

```bash
mkdir -p build/ninja-manual build/ninja-multi
ninja
./build/ninja-manual/hello
ninja -f build-multi.ninja -j4
./build/ninja-multi/hello
```

两次运行分别输出 `hello` 和 `answer = 42`。
配置字段与增量构建行为见[Ninja 文章](../../docs/toolchain-basics/05-ninja.md)。

VS Code 练习需要将**本目录单独作为工作区打开**。
安装推荐的 clangd、CMake Tools 和 Microsoft C/C++ 扩展，按 `Command+Shift+B` 构建。
macOS 调试配置使用 `cppdbg` 和 LLDB；Linux 使用 GDB 时按[调试配置文章](../../docs/toolchain-basics/19-vscode-launch.md)调整。
Windows 的可执行文件后缀、生成器和调试适配器需另行配置。

本目录是普通头文件工程。本项目根目录的“运行当前 Tour 示例”脚本只支持两版书籍的编号示例，因此不负责启动这里的程序。

本次验证范围与工具版本见[系列索引](../../docs/toolchain-basics/README.md#验证范围)。
每篇的审查问题、改进和实际验证结果见[审查记录](../../docs/toolchain-basics/REVIEW.md)。
