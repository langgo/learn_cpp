# 01 工具链概览

编译器把源码转换为对象文件，链接器把对象文件和库组成程序。构建工具安排这些动作，语言服务器为编辑器解析代码。它们可以共享参数，但承担不同职责。

本章先运行一个完整程序，再把编译、构建、编辑和调试放到同一张图中。示例命令用于 macOS/Linux 的 GCC 或 Clang 兼容工具链，统一采用 C++23；源码只使用 C++98 已有的语法和接口。

## 1. 先运行一个程序

在独立练习目录创建 `hello.cpp`：

```cpp
#include <iostream>

int main()
{
    std::cout << "hello\n";
}
```

在文件所在目录执行：

```bash
mkdir -p build/direct
c++ --version
c++ -std=c++23 -Wall -Wextra -Wpedantic hello.cpp -o build/direct/hello
./build/direct/hello
```

```text
hello
```

`c++` 是本机 C++ 驱动的常见入口，也可以换成已安装的 `g++` 或 `clang++`。先看 `--version`，不能只凭命令名判断用了谁：macOS 的 `/usr/bin/g++` 通常是 AppleClang。

`-std=c++23` 选择语言模式，`-Wall -Wextra -Wpedantic` 开启常见诊断，`-o` 指定产物。工具能接受 C++23 模式，不等于它的编译器和标准库已经实现了全部 C++23 功能。

## 2. 每一层负责什么

```text
构建描述                 构建规则                   动作与产物
CMakeLists.txt → CMake → Makefile / build.ninja → Make / Ninja
                                                ↓
源码 + 头文件 / 模块接口 → 编译器 → 对象文件 → 链接器 → 程序

编译数据库 + 当前源码 → clangd / IntelliSense → 补全、跳转、诊断
程序 + 调试信息       → LLDB / GDB             → 断点、变量、调用栈
```

| 名称 | 职责 |
|---|---|
| GCC | GNU 编译器套件，包含 C、C++ 等语言的前端与代码生成能力 |
| `g++`、`clang++` | C++ 驱动，组织编译、汇编和链接，并处理 C++ 运行库要求 |
| LLVM | 编译器基础设施；Clang 使用它的优化与代码生成组件 |
| AppleClang | Apple 随 Xcode/Command Line Tools 提供的 Clang，配合 Apple SDK |
| 链接器 | 解析外部符号、处理库依赖并生成可执行文件或共享库 |
| CMake、Meson | 根据项目和目标描述生成或组织构建规则 |
| Make、Ninja | 按依赖执行规则，决定本次需要重建哪些产物 |
| Bazel、Blade | 自身组织目标图、配置与构建动作；不能把它们的 BUILD 规则互换 |
| clangd、IntelliSense | 解析代码，服务于编辑器；诊断通过不代表链接或运行通过 |
| LLDB、GDB | 调试已经生成的程序，需要匹配的产物和调试信息 |

CMake 可以配 Make，也可以配 Ninja。GCC 可以用于构建，clangd 可以用于编辑。工具之间的配合取决于参数、头文件、标准库和产物格式是否一致。

### 编译器、标准库和 SDK

| 配置 | 决定什么 |
|---|---|
| 编译器版本 | 支持哪些语法、优化和目标架构 |
| `-std=...` | 本次使用哪个语言模式 |
| 标准库实现与版本 | `std::vector`、`std::format` 等接口如何实现、哪些接口可用 |
| SDK（Software Development Kit） | 平台开发工具、头文件、库和接口资料 |
| sysroot | 编译器查找目标系统头文件和库时使用的根目录 |
| 部署目标 | 程序承诺支持的最低运行系统版本 |

LLVM 的版本号、C++ 标准版本和 SDK 版本是不同概念。BMI、对象文件和第三方库也不能仅凭版本数字相近就混用。

## 3. 把编译和链接分开观察

仍使用第一节的 `hello.cpp`，在其所在目录执行：

```bash
c++ -std=c++23 -E hello.cpp -o build/direct/hello.ii
c++ -std=c++23 -S hello.cpp -o build/direct/hello.s
c++ -std=c++23 -Wall -Wextra -Wpedantic -c hello.cpp -o build/direct/hello.o
c++ build/direct/hello.o -o build/direct/hello
./build/direct/hello
```

| 参数 | 产物或动作 |
|---|---|
| `-E` | 预处理结果，包含本次头文件与宏展开 |
| `-S` | 机器汇编文本 |
| `-c` | 对象文件，不执行最终链接 |
| 传入 `.o` | 链接已有对象文件 |

前三条是观察不同阶段的独立命令，不要求先生成 `.ii` 才能生成 `.s`。实际工作通常用第一节的一条驱动命令完成编译与链接。

GNU GCC 的 `gcc` 可以根据 `.cpp` 后缀选择 C++ 前端，但最终链接不会默认补齐 C++ 标准库。因此，C++ 程序通常用 `g++` 完成最终链接。Clang 中也应区分 `clang` 和 `clang++` 的驱动模式。

## 4. 从命令走向构建规则

先在 `hello.cpp` 同级创建 `Makefile`。配方行以 Tab 开头：

```makefile
CXXFLAGS += -std=c++23 -Wall -Wextra -Wpedantic

build/make/hello: build/make/hello.o
	$(CXX) build/make/hello.o -o build/make/hello

build/make/hello.o: hello.cpp
	mkdir -p build/make
	$(CXX) $(CXXFLAGS) -c hello.cpp -o build/make/hello.o
```

```bash
make CXX=c++ build/make/hello
./build/make/hello
```

Make 根据依赖和修改时间安排动作。这份最小规则只追踪 `hello.cpp`，还没有记录头文件或编译选项变化；完整的增量规则见[下一章](02-project-setup-from-scratch.md)。

也可以在同一源码目录创建完整的 `CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.21)
project(Hello LANGUAGES CXX)

add_executable(hello hello.cpp)
set_target_properties(hello PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(hello PRIVATE -Wall -Wextra -Wpedantic)
endif()
```

```bash
cmake -S . -B build/cmake -G 'Unix Makefiles' -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/cmake --target hello
./build/cmake/hello
```

`CXX_STANDARD_REQUIRED` 防止退回旧标准，`CXX_EXTENSIONS OFF` 选择 ISO 命名模式；它不保证编译器拒绝一切扩展。

配置阶段生成规则，构建阶段调用 Make。换成 Ninja 时选择新的目录和 `-G Ninja`，不要直接修改生成的 Makefile 或 build.ninja。

## 5. 编辑器需要真实编译参数

`compile_commands.json` 记录每个翻译单元的源码、工作目录和命令。CMake 的 Make/Ninja 生成器在配置阶段导出它，文件位于本例的 `build/cmake/`。

在源码目录创建 `.clangd`：

```yaml
CompileFlags:
  CompilationDatabase: build/cmake
```

已安装 clangd 时，可以直接检查：

```bash
clangd --check=hello.cpp --compile-commands-dir=build/cmake
```

如果构建通过而编辑器报错，先核对语言服务器路径、此文件采用的数据库条目、头文件目录和宏。`clangd.fallbackFlags` 只为缺少合适编译命令的情况提供后备参数，不能修正已有数据库里的错误设置。

VS Code 的 `tasks.json` 调用构建命令，`launch.json` 选择程序和工作目录，`settings.json` 配置扩展。语言分析、构建和调试仍是三条不同链路。

## 6. 模块增加了前置依赖

C++20 引入模块机制，C++23 标准库提供具名模块 `std` 和 `std.compat`。导入者编译前，需要匹配的模块接口产物可用；部分接口还需要对象文件参与最终链接。

```text
模块接口 → 编译模块接口产物（BMI）及所需对象
导入者 + BMI → 编译导入者对象
导入者对象 + 模块对象 / 库 → 链接程序
```

BMI 的格式属于实现细节，Clang 常使用 `.pcm`。编译器、标准库、语言模式、宏和目标设置可能影响兼容性。具名模块不导出宏，使用 `assert` 等宏时仍需包含相应头文件。

本系列的主要实验使用文本头文件，让读者先掌握构建与链接。标准库模块的安装和构建条件需另外核对，不能用一条 `-std=c++23` 代替。

## 7. 按失败阶段排查

| 现象 | 优先检查 |
|---|---|
| 配置找不到编译器或生成器 | 工具是否安装、PATH、已有 CMake 缓存 |
| 编译找不到头文件 | 包是否准备、包含目录、语言模式、SDK |
| 链接出现未定义符号 | 对象或库是否加入、C++ 驱动、符号与 ABI |
| 运行找不到共享库 | 安装布局、运行时搜索路径、架构 |
| 编辑器与构建诊断不同 | 数据库记录、语言服务器版本、模块接口 |

接下来用[同一份多文件源码](02-project-setup-from-scratch.md)比较构建方式，再通过[链接实验](03-compilation-linking-and-abi.md)观察对象、库与运行时加载。
本项目特有的双编译器和模块任务见[工作区附录](WORKSPACE.md)。

## 参考资料

- [GCC：C++ 驱动](https://gcc.gnu.org/onlinedocs/gcc/Invoking-G_002b_002b.html)、[Clang 工具链](https://clang.llvm.org/docs/Toolchain.html)。
- [CMake 构建系统](https://cmake.org/cmake/help/latest/manual/cmake-buildsystem.7.html)、[编译数据库](https://cmake.org/cmake/help/latest/variable/CMAKE_EXPORT_COMPILE_COMMANDS.html)、[Ninja 手册](https://ninja-build.org/manual.html)。
- [clangd 编译命令](https://clangd.llvm.org/design/compile-commands)、[标准 C++ 模块](https://clang.llvm.org/docs/StandardCPlusPlusModules.html)、[libc++ 模块](https://libcxx.llvm.org/Modules.html)。
- [本系列环境与验证范围](VALIDATION.md)。

[目录](README.md) · [下一章](02-project-setup-from-scratch.md)
