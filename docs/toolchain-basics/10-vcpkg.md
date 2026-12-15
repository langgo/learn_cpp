# 10 vcpkg：用 manifest 管理库

vcpkg 根据 ports、features 和 triplet 获取或构建 C/C++ 库。
推荐用项目内 `vcpkg.json` 声明依赖，即 manifest 模式。
本篇提供完整 manifest 消费工程；本轮执行结果见[审查记录](REVIEW.md)。

## 1. 准备工具

先按[官方入门](https://learn.microsoft.com/en-us/vcpkg/get_started/get-started)准备 vcpkg checkout 和可执行文件。
macOS/Linux 通常在 checkout 中执行 `./bootstrap-vcpkg.sh`；Windows 使用对应批处理入口。
以下命令假定 `VCPKG_ROOT` 已指向已准备好的安装目录：

```bash
"$VCPKG_ROOT/vcpkg" version
"$VCPKG_ROOT/vcpkg" help install
```

`VCPKG_ROOT` 是工具安装位置，不是项目源码或依赖安装目录。

除编译器与 CMake 外，port 可能还需要额外构建工具。
本轮 fmt port 的安装步骤需要 `pkg-config` 处理 `.pc` 文件；macOS 可以用 `brew install pkg-config` 准备该工具。
缺工具时先读取最早的 port 错误，不把后续的 CMake 配置失败当成根因。

## 2. 声明依赖

项目的[包管理专用练习](../../examples/toolchain-basics/dependencies)已经提供 `main.cpp`、`CMakeLists.txt` 和 `vcpkg.json`。
`main.cpp` 实际调用 `fmt::print()`；Conan 和 vcpkg 使用同一份程序，分别采用不同构建目录。

完整 `vcpkg.json`：

```json
{
  "name": "dependency-basics",
  "version-string": "0.1.0",
  "dependencies": ["fmt"]
}
```

这是最小 manifest。其包版本取决于所选 registry 状态。
下面的 baseline 是版本管理的后续步骤，不是运行这个无版本约束 manifest 的前提。
需要固定 registry 时，在 manifest 所在目录执行：

```bash
"$VCPKG_ROOT/vcpkg" x-update-baseline --add-initial-baseline
```

该命令会修改 manifest，需要审阅并提交生成的 `builtin-baseline`。
`x-` 前缀命令应先核对所用 vcpkg 版本的帮助，不手工填写猜测的提交哈希。

## 3. 理解 triplet

| triplet | 常见目标环境 |
|---|---|
| `arm64-osx` | Apple Silicon macOS |
| `x64-osx` | Intel macOS |
| `x64-linux` | x86-64 Linux |
| `x64-windows` | x86-64 Windows，具体链接策略见 triplet |

triplet 不只有架构。它也可定义库链接方式、CRT、编译配置和工具链设置。
交叉编译还要区分 host triplet 与目标 triplet。

## 4. 接入 CMake

从仓库根目录先进入 `examples/toolchain-basics/dependencies`。
以下以 Apple Silicon 和 Unix Makefiles 为例，`VCPKG_ROOT` 指向已 bootstrap 的 checkout：

```bash
cmake -S . -B build/from-vcpkg -G 'Unix Makefiles' \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
  -DVCPKG_TARGET_TRIPLET=arm64-osx
cmake --build build/from-vcpkg --parallel 4
./build/from-vcpkg/hello
```

toolchain 在配置阶段处理 manifest 依赖并设置包搜索路径。
完整的消费工程如下，与 Conan 文章相同，无需额外拼接片段：

```cpp
#include <fmt/format.h>

int main()
{
    fmt::print("answer = {}\n", 42);
}
```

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

```text
answer = 42
```

包提供的导入目标携带头文件、库和传递依赖，无需手工复制 `-I`、`-L`。

## 5. 常用命令

在 manifest 所在目录执行：

```bash
"$VCPKG_ROOT/vcpkg" search fmt
"$VCPKG_ROOT/vcpkg" install --triplet arm64-osx
```

`search` 查询 port。manifest 模式的 `install` 按清单安装，不把包名逐个追加到命令中。
依赖变化先改 manifest；不要把 classic 模式的全局安装和项目 manifest 混为一套状态。

## 6. 版本与常见错误

baseline 为 registry 中的依赖设定默认版本下限；`version>=` 和 `overrides` 还会影响最终版本选择。
baseline 不是独立锁文件。稳定构建还需固定 vcpkg checkout、registry、manifest、triplet 和工具链。

| 现象 | 检查 |
|---|---|
| CMake 找不到库 | 是否在首次配置时传入 toolchain，是否启用了正确 manifest |
| 目标架构不匹配 | triplet、编译器目标架构与库产物是否一致 |
| 更换 triplet 后仍链接旧库 | 新建构建目录，避免旧缓存 |
| 下载通过，编译依赖失败 | 查具体 port 构建日志和系统工具，不直接归因于业务源码 |

书籍工程没有接入 vcpkg；此目录是专门演示依赖安装与消费的独立练习。

参考：[Manifest 模式](https://learn.microsoft.com/en-us/vcpkg/concepts/manifest-mode) · [Triplets](https://learn.microsoft.com/en-us/vcpkg/users/triplets) · [CMake 集成](https://learn.microsoft.com/en-us/vcpkg/users/buildsystems/cmake-integration)。
