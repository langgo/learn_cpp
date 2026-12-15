# 03 编译、链接与 ABI

本章把一个 C 实现链接到 C++ 程序，依次观察对象文件、静态库、共享库和运行时加载。实验只有三个源码文件，可独立于其他章节完成。

命令用于 macOS/Linux 的 GCC/Clang 兼容驱动。C++ 按 C++23 验证，调用者只使用 C++98 已有的语法和接口；平台专用命令分别标注。

## 1. 编译器选择与命令行

| 工具链 | 常见驱动与配套 | 工程上要确认的条件 |
|---|---|---|
| GNU | `gcc` / `g++`；常配 `libstdc++` 和 GNU Binutils | 发行版版本、`libstdc++` 版本、目标架构和系统 libc |
| 上游 LLVM | `clang` / `clang++`；可配 `libc++` 或 `libstdc++`、`lld` | 目标平台、编译与链接使用的标准库、sysroot、链接器 |
| Apple | Xcode 或 CLT 的 `clang` / `clang++`、Apple SDK、`libc++`、系统链接器 | `xcode-select` 选择、SDK、部署目标、架构 |
| MSVC | `cl.exe`、`link.exe`、MSVC STL、Windows SDK | 开发终端环境、工具集、x64/ARM64、运行库 `/MD` 或 `/MT` 及 Debug 变体 |
| `clang-cl` | LLVM Clang 的 MSVC 风格驱动 | 通常配 Windows SDK 和 MSVC 生态；不是使用 GNU 参数的 `clang++` 的简单别名 |

`-I` 指定头文件搜索路径，`-D` 定义宏，`-L` 和 `-l` 用于链接时查找库。它们不设置程序启动时的库搜索路径。编译 `.c` 用 C 模式，编译 `.cpp` 用 C++ 模式；只要最终需要 C++ 运行库，通常用 C++ 驱动做最终链接。

预定义宏可用于确认驱动当前选择的语言模式，无需创建源文件：

```bash
cc -E -dM -x c /dev/null
```

## 2. 实验：文本头文件、对象文件、静态库、共享库

翻译单元（translation unit）是预处理后的编译输入，通常包含一个源文件及它包含的头文件内容。不同源文件分别预处理和编译，不会因包含同一头文件而合成一个单元。

头文件通常放声明，实现编译到对象文件。需要跨翻译单元使用的普通函数应有可链接的定义。模板与 `inline` 定义通常放头文件（或模块接口），但跨翻译单元仍须遵守 ODR（One Definition Rule，单一定义规则）。

在**新建的空目录**创建以下三个文件。示例需要 macOS 或 Linux 的 Clang/GCC 兼容驱动与配套的 `ar`；未覆盖 Windows 命令语法。

`plus.h`：

```cpp
#pragma once

// C++ 模式使用 C 语言链接；C 模式跳过包装，保留函数声明。
#ifdef __cplusplus
extern "C" {
#endif

// 调用者保证 value 小于 int 的最大值，避免有符号溢出。
int plus_one(int value);

#ifdef __cplusplus
}
#endif
```

`plus.c`：

```c
#include "plus.h"

int plus_one(int value)
{
    return value + 1;
}
```

`main.cpp`：

```cpp
#include "plus.h"
#include <iostream>

int main()
{
    std::cout << "answer = " << plus_one(41) << '\n';
}
```

以下操作在这三个文件所在目录执行。先查看驱动将调用的实际工具：

```bash
c++ -### -std=c++23 main.cpp -o app
```

`-###` 打印命令，不编译和链接；下面再实际生成对象和程序。

### 编译对象文件

```bash
# C 实现生成位置无关代码，后续可用于共享库。
cc -Wall -Wextra -Wpedantic -fPIC -c plus.c -o plus.o
# 只生成调用者对象，外部函数的符号留给链接阶段解析。
c++ -std=c++23 -Wall -Wextra -Wpedantic -c main.cpp -o main.o
```

### 检查缺少定义时的链接错误

```bash
# 链接错误：只提供 main.o，没有 plus_one 的定义，预期失败。
c++ main.o -o broken
```

此命令预期返回非零状态，并报告未定义符号。继续下面的库构建，观察补齐定义后的变化。

### 静态库

`ar` 应与目标平台配套。macOS 若 PATH 中有其他归档器，可用 `/usr/bin/ar` 替代下面的 `ar`。

```bash
# 归档只收集对象文件，最终链接仍由 C++ 驱动完成。
ar rcs libplus.a plus.o
c++ main.o ./libplus.a -o app-static
./app-static
```

```text
answer = 42
```

### 共享库：macOS

```bash
# install name 使用 @rpath，由使用者的运行时搜索路径解析。
cc -dynamiclib -Wl,-install_name,@rpath/libplus.dylib plus.o -o libplus.dylib
# @loader_path 让程序从自身所在目录查找这个库。
c++ main.o ./libplus.dylib -Wl,-rpath,@loader_path -o app-shared
./app-shared
```

### 共享库：Linux

以下为 Linux 参考命令，与 macOS 分支选择其一：

```bash
cc -shared -Wl,-soname,libplus.so plus.o -o libplus.so
# 单引号保留 $ORIGIN，交给动态加载器解释，避免 shell 提前展开。
c++ main.o ./libplus.so -Wl,-rpath,'$ORIGIN' -o app-shared
./app-shared
```

静态库和共享库程序都打印 `answer = 42`。`app-static` 只说明 **plus** 被静态链接，不代表标准库或系统库也静态。`extern "C"` 为接口指定 C 语言链接；它不是把 C++ 类、异常或容器变成可跨编译器传递的 C ABI。

GNU 风格链接器查找静态归档时，常要求先列引用者，再列提供符号的归档，例如 `main.o -lplus`。循环依赖优先重构库边界，不应默认用「强制加载所有归档成员」解决。

## 3. 运行时找库：平台不同，规则不同

| 平台 | 格式与产物 | 检查工具与运行时机制 |
|---|---|---|
| Linux | ELF：`.o`、`.a`、`.so` | `readelf -d app` 看 `NEEDED`、`RPATH`、`RUNPATH`；`nm -C` 看符号；`$ORIGIN` 表示包含该对象的目录 |
| macOS | Mach-O：`.o`、`.a`、`.dylib` | `otool -L app` 看依赖的 install name；`otool -l app` 看 `LC_RPATH`；dyld 解释 `@rpath`、`@loader_path`、`@executable_path` |
| Windows | COFF/PE：`.obj`、`.lib`、`.dll`、`.exe` | `dumpbin /DEPENDENTS app.exe` 检查 DLL 依赖；`.lib` 可能是静态库，也可能是 DLL 导入库，链接通过不表示 DLL 已随包发布 |

Linux/glibc 的 `DT_RUNPATH` 用于该对象的直接依赖，不替整棵依赖树传递；旧 `DT_RPATH` 的继承与优先级不同。`LD_LIBRARY_PATH` 适合临时诊断，不适合作为通用发布契约。macOS 的 `@loader_path` 相对于加载该依赖的映像，`@executable_path` 相对于主程序。两者不能互换；也不要把动态加载器的行为和 `-L` 混为一谈。

接上一个实验，检查 macOS 产物：

```bash
file app-shared
# 查看 main.o 尚未定义、需要链接阶段提供的符号。
nm -u main.o
# 查看共享库依赖与 LC_RPATH 记录。
otool -L app-shared
otool -l app-shared | sed -n '/LC_RPATH/,+2p'
```

Linux 对应的参考操作：

```bash
file app-shared
nm -C main.o
readelf -d app-shared
```

要复现「链接成功但启动失败」，把程序复制到不含相应共享库的独立目录，再从该目录运行，观察加载器报告。原目录中的程序和库仍保留。发布时要从安装目录或干净环境运行，不要仅在构建目录里验证。

在实验目录创建 `isolated/`，不要向其中复制共享库：

```bash
mkdir isolated
cp app-shared isolated/
./isolated/app-shared
```

macOS 使用 `@loader_path`，Linux 使用 `$ORIGIN`，因此该程序会在自己的新位置寻找库。
未配置额外库搜索路径时，预期启动失败；可观察 `Library not loaded` 或 `error while loading shared libraries` 等关键诊断。
同一个程序在原目录仍可运行，说明编译、链接和运行时加载是不同检查。


## 4. API、ABI 与二进制包匹配

API（Application Programming Interface）是源码使用的编程接口。ABI（Application Binary Interface）是二进制层约定，包括符号命名、数据布局、对齐、调用约定、异常处理和二进制格式等。
可以通过重新编译适配的 API 变更，不一定能通过只替换 DLL 或 `.so` 适配。

| 常踩的坑 | 可执行的维护约定 |
|---|---|
| 头文件与库不来自同一版本 | 用包管理器或导入目标统一传递头文件和库，不手配两套目录 |
| `arm64` 和 `x86_64` 混用，或部署机器过旧 | 检查产物架构与最低系统版本；在最低支持环境做安装后冒烟测试 |
| C++ 标准库、CRT 或影响布局的宏不同 | 对齐依赖包的编译配置；MSVC 单次链接中的模块应使用一致的运行库选项 |
| 分配与释放跨 DLL/运行库边界 | 在创建对象的库提供对应销毁函数；不要让调用方猜该用哪个分配器 |
| 导出 STL 类型、模板实例或异常 | 跨版本插件优先用明确版本的 C ABI、固定宽度字段和不透明句柄；异常在库内转换为错误码 |
| 共享库的符号或布局发生不兼容变化 | 明确 ABI 政策；Linux 常用 SONAME 主版本管理，配合下游兼容测试，不靠版本号猜兼容 |

## 5. 调试入口与现代模块

| 线索 | 问题通常在哪一层 |
|---|---|
| `file not found` / `No such file`，指向头文件 | 编译参数、依赖发现或代码生成顺序 |
| `undefined reference` / `Undefined symbols` / `LNK2019` | 链接时缺少定义、库没有加入、符号或 ABI 对不上 |
| `duplicate symbol` / `multiple definition` | 定义重复、目标重复编入、ODR 违规 |
| `Library not loaded` / `error while loading shared libraries` | 启动时的运行环境、安装布局、加载路径或架构 |
| `module 'std' not found` / 模块格式不匹配 | BMI 未生成、未传给消费方，或由不同编译器和不匹配的参数生成 |

C++20 的具名模块改变了依赖图：导入者编译前需要模块接口可用。
CMake 3.28 起正式支持 `FILE_SET CXX_MODULES`，但仍需要支持的编译器与生成器；本系列普通头文件工程的 CMake 3.21 前提不覆盖模块构建。

头文件单元、项目具名模块和 `import std;` 有不同的支持条件，应按具体组合核对手册。BMI 属于实现产物，不能当作跨工具链发布的普通头文件。

## 继续阅读

检查顺序是对象符号、链接输入、产物架构，再到运行时搜索路径。下一章通过[安装与导出](04-build-and-dependency-management.md)把库交给独立消费者。
本机结果和未运行的平台分支见[验证记录](VALIDATION.md)。

参考：[Clang 工具链](https://clang.llvm.org/docs/Toolchain.html) · [Linux ld.so](https://man7.org/linux/man-pages/man8/ld.so.8.html) · [MSVC CRT](https://learn.microsoft.com/en-us/cpp/build/reference/md-mt-ld-use-run-time-library) · [CMake 模块支持](https://cmake.org/cmake/help/latest/manual/cmake-cxxmodules.7.html)。

[目录](README.md) · [上一章](02-project-setup-from-scratch.md) · [下一章](04-build-and-dependency-management.md)
