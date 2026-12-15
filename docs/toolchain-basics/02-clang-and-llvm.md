# 02 Clang 与 LLVM：选择编译器和标准库

`clang++` 是 Clang 的 C++ 驱动。LLVM 提供中间表示、优化与代码生成等基础设施。
编译普通程序时调用 `clang++`，无需寻找一个叫 `llvm` 的编译命令。

编译器的基础操作不要求 Makefile 或 CMakeLists.txt，只需要源码和完整命令。
本篇命令从仓库根目录先进入公共练习：

```bash
cd examples/toolchain-basics
```

## 1. 确认版本与路径

```bash
command -v clang++
clang++ --version
```

本机有两套工具：

| 入口 | 本次检查结果 | 本项目用途 |
|---|---|---|
| `/usr/bin/clang++` | AppleClang 21.0.0 | 第一版示例构建 |
| `/opt/homebrew/opt/llvm@20/bin/clang++` | 上游 Clang 20.1.8 | 第三版官方 libc++ 模块构建 |

Apple 和 LLVM 使用各自的版本体系。版本数字大小不能证明模块产物兼容。

## 2. 最小编译

`hello.cpp` 是完整程序，与 GCC 文章使用同一份源码：

```cpp
#include <iostream>

int main()
{
    std::cout << "hello\n";
}
```

在[公共练习目录](../../examples/toolchain-basics/README.md)运行：

```bash
mkdir -p build/clang
clang++ -std=c++23 -Wall -Wextra -Wpedantic -g -O0 hello.cpp -o build/clang/hello
./build/clang/hello
```

```text
hello
```

编译公共练习的两个翻译单元：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude \
  src/main.cpp src/math.cpp -o build/clang/answer
./build/clang/answer
```

```text
answer = 42
```

GCC 与 Clang 的常用驱动选项相近。`clang` 是 C 驱动；C++ 最终链接通常使用 `clang++`。

## 3. 只检查语法或观察中间结果

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -fsyntax-only hello.cpp
clang++ -std=c++23 -S -emit-llvm hello.cpp -o build/clang/hello.ll
clang++ -std=c++23 -### hello.cpp -o build/clang/hello
```

| 操作 | 得到什么 |
|---|---|
| `-fsyntax-only` | 解析与语义诊断，不生成可执行文件 |
| `-S -emit-llvm` | LLVM IR 文本；不是机器汇编 |
| `-###` | 驱动内部命令，便于检查链接器和默认选项 |
| `-v` | 执行并显示详细信息，可观察头文件搜索目录 |

检查语法通过，不代表其他翻译单元提供了定义，也不代表链接或运行通过。

## 4. 编译器与标准库分别选择

`std::vector` 等接口来自 C++ 标准库实现。常见实现为 `libc++` 与 `libstdc++`。
macOS AppleClang 默认使用 libc++；Linux Clang 经常配合 libstdc++。

```bash
# 本机 macOS 可用；其他平台先确认安装了 libc++ 的头文件和运行库
clang++ -std=c++23 -stdlib=libc++ hello.cpp -o build/clang/hello-libcxx
./build/clang/hello-libcxx
```

`-std=c++23` 选择语言模式。`-stdlib=libc++` 选择标准库实现。
后者不能自动安装标准库，二者也不能保证 `std::print` 或 `import std;` 已可用。

## 5. 本项目为什么固定 LLVM 20

第三版示例保留原书的 `import std;`。
它需要官方模块源码、预编译模块接口（BMI）、链接对象和匹配的编译选项。

```text
std.cppm → std.pcm → std.o
示例.cpp + std.pcm → 编译，并与 std.o 等对象链接 → 程序
```

[第三版 CMake](../../a-tour-of-cpp-3rd-edition/CMakeLists.txt)负责这些依赖。
[工作区设置](../../.vscode/settings.json)同时选用了 LLVM 20 的 clangd，供编辑器读取相应模块。
普通练习采用头文件，因此无需模块预编译；这不构成对书籍模块入口的替换。

## 6. 常见错误

| 现象 | 原因与处理 |
|---|---|
| `module 'std' not found` | 未构建匹配的 BMI，或未提供模块路径；先走项目模块构建入口 |
| 缺少 `<iostream>` | 检查 SDK、标准库头文件和驱动搜索路径 |
| 能构建但编辑器有红线 | 核对 clangd 版本和编译数据库，见[clangd](12-clangd.md) |
| 换编译器后 CMake 仍用旧版本 | 使用新的构建目录；缓存记录了原编译器 |

参考：[Clang 工具链](https://clang.llvm.org/docs/Toolchain.html) · [Clang 命令参考](https://clang.llvm.org/docs/ClangCommandLineReference.html) · [标准 C++ 模块](https://clang.llvm.org/docs/StandardCPlusPlusModules.html)。
