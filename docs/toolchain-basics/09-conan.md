# 09 Conan 2：声明依赖并接入 CMake

Conan 管理 C/C++ 库的版本、配置与二进制包。
它解析依赖并提供构建信息；CMake 仍负责构建使用这些库的程序。
本篇使用 Conan 2；本轮实际验证范围见[审查记录](REVIEW.md)。

## 1. 先看版本与 profile

本文使用 **Conan 2**，不直接套用 Conan 1 的生成器与命令。

```bash
conan --version
conan profile list
```

首次使用且没有默认 profile 时：

```bash
conan profile detect
conan profile show -pr:h default -pr:b default
```

profile 描述操作系统、架构、编译器、标准库和构建类型等。
自动探测结果需人工核对，不能保证它就是项目需要的工具链。
已有 profile 时先检查内容，不用 `--force` 覆盖。

| profile | 描述 |
|---|---|
| host，`-pr:h` | 最终产物的目标环境 |
| build，`-pr:b` | 构建时运行工具的环境 |

本机构建时二者可能相同；交叉编译时通常不同。

## 2. 最小完整工程

项目已提供[包管理专用练习](../../examples/toolchain-basics/dependencies)。
这里只有这个练习依赖 fmt，其他基础示例与书籍工程仍使用各自的依赖约定。

```text
dependencies/
  main.cpp
  CMakeLists.txt
  conanfile.txt
```

`main.cpp` 实际调用 fmt 输出结果：

```cpp
#include <fmt/format.h>

int main()
{
    fmt::print("answer = {}\n", 42);
}
```

完整 `CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.20)
project(DependencyBasics LANGUAGES CXX)

find_package(fmt CONFIG REQUIRED)
add_executable(hello main.cpp)
target_compile_features(hello PRIVATE cxx_std_23)
set_target_properties(hello PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(hello PRIVATE fmt::fmt)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(hello PRIVATE -Wall -Wextra -Wpedantic)
elseif(MSVC)
    target_compile_options(hello PRIVATE /W4)
endif()
```

完整 `conanfile.txt`：

```ini
[requires]
fmt/11.0.2

[generators]
CMakeDeps
CMakeToolchain
```

`CMakeDeps` 生成包配置，`CMakeToolchain` 生成工具链文件。
`find_package()` 找到包，`fmt::fmt` 把头文件、库与传递要求接入程序。

## 3. 安装依赖并构建

从仓库根目录先执行 `cd examples/toolchain-basics/dependencies`。
需要可访问配置的 Conan remote。按第 1 节准备并核对默认 profile 后执行：

```bash
conan remote list
conan install . -of build/conan \
  -pr:h default -pr:b default \
  -s:h build_type=Debug -s:h compiler.cppstd=23 --build=missing
cmake -S . -B build/from-conan -G 'Unix Makefiles' \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/build/conan/conan_toolchain.cmake"
cmake --build build/from-conan --parallel 4
./build/from-conan/hello
```

```text
answer = 42
```

| 选项 | 用途 |
|---|---|
| `-of` | 指定生成文件目录 |
| `-s:h` | 覆盖 host settings |
| `--build=missing` | 没有匹配二进制包时允许从源码构建 |
| `CMAKE_TOOLCHAIN_FILE` | 让 CMake 使用 Conan 提供的构建信息 |

Debug 包配合 Debug 工程。Release 应使用对应 settings 和新构建目录。
不要以“包版本相同”推断 Debug、Release 或不同标准库的二进制可以互换。

## 4. 一个完整的 profile 示例

自动探测适合第一次了解环境；已有 profile 先检查，不强制覆盖。
本项目提供以下 Apple Silicon、AppleClang 21 的 profile，保存在 `profiles/macos-appleclang`：

```ini
[settings]
os=Macos
arch=armv8
compiler=apple-clang
compiler.version=21
compiler.libcxx=libc++
compiler.cppstd=23
build_type=Debug

[conf]
tools.build:compiler_executables={"c": "/usr/bin/clang", "cpp": "/usr/bin/clang++"}
```

在相同环境可以把 install 命令的 `-pr:h default -pr:b default` 改为：

```bash
conan install . -of build/conan \
  -pr:h profiles/macos-appleclang -pr:b profiles/macos-appleclang --build=missing
```

profile 中的编译器版本和路径必须符合实际安装；它不是跨平台通用配置。
`tools.build:compiler_executables` 固定本例实际使用的驱动，而不仅声明一个版本数字。

## 5. 依赖图与锁文件

```bash
conan graph info . -pr:h default -pr:b default \
  -s:h build_type=Debug -s:h compiler.cppstd=23
conan lock create . -pr:h default -pr:b default \
  -s:h build_type=Debug -s:h compiler.cppstd=23 --lockfile-out=conan.lock
```

后续 `conan install` 加 `--lockfile=conan.lock`，并保持相同的 profiles/settings。
锁文件限制解析到的依赖版本和 recipe revision；它不固定编译器安装、系统 SDK 或所有二进制产物。

## 6. 常见错误

| 现象 | 检查 |
|---|---|
| 找不到匹配二进制包 | profile、选项、构建类型；是否允许源码构建 |
| CMake 找不到 fmt | 是否传入生成的 toolchain；是否先执行 install |
| 链接时标准库符号不匹配 | profile 中的编译器与 libcxx 是否符合实际构建 |
| Conan 1 示例不能运行 | 先确认客户端主版本和生成器接口 |

本项目书籍工程没有调用 Conan。工具首次使用、远端下载和本机缓存是独立步骤；本轮结果见审查记录。

参考：[Conan 2 入门](https://docs.conan.io/2/tutorial/consuming_packages.html) · [Profiles](https://docs.conan.io/2/reference/config_files/profiles.html) · [CMakeToolchain](https://docs.conan.io/2/reference/tools/cmake/cmaketoolchain.html)。
