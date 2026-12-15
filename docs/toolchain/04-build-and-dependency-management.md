# 04 项目构建与依赖管理

构建系统回答「怎么把源码变成目标」；包管理器回答「用哪份依赖，从哪里取得，为哪套工具链构建」。二者通常同时使用。

本章有两个独立实验：`hello-fmt/` 演示第三方包消费，`tour-package/` 演示自己的库如何安装和导出。每个实验使用自己的源码、构建目录和依赖来源。

```text
依赖声明 + 版本约束 + 平台/编译配置
  → 解析依赖图 → 下载或构建包 → 提供头文件、库和 CMake 配置
  → find_package() 发现包 → target_link_libraries() 接入目标
  → 构建 → 测试 → 安装 → 下游使用安装产物
```

## 1. 先认清依赖的来源

| 方式 | 适合 | 要维护的边界 |
|---|---|---|
| 系统包（apt/dnf、Homebrew 等） | 系统工具和平台紧耦合的依赖；固定发行版的部署 | 系统版本决定包版本；Linux 常把开发头文件和运行库拆包；不要默认把本机安装路径写进项目 |
| Conan 2 | 多编译器、多平台、私有二进制包和 profile 管理 | recipe、host/build profile、选项、锁文件、远端及二进制可用性 |
| vcpkg manifest | 用统一的 ports、features、triplet 管理库；与 CMake/Visual Studio 配合 | registry 和 baseline、工具本身的版本、目标/主机 triplet、二进制缓存 |
| `FetchContent` / `add_subdirectory` | 外部库适合源码同构建，小项目可接受配置时拉取 | 固定提交或归档哈希；控制网络、许可、构建选项和重复依赖；不是通用解算器 |
| vendoring / Git submodule | 离线或必须审计的少量依赖 | 手工升级、补丁、许可与传递依赖；submodule 固定的是仓库提交，不解析 C++ ABI |
| `ExternalProject_Add` | 单独配置、构建和安装的依赖或 superbuild | 默认在构建阶段执行；不能假定外部产物在本次配置阶段已存在，也不会自动产生可链接目标 |
| pkg-config | 在 Unix 环境消费已有 `.pc` 元数据 | `pkg-config --cflags --libs libcurl` 返回参数，不负责下载安装；交叉编译要限制搜索到目标 sysroot |

头文件库也不等于没有依赖：模板编译需要包含路径、编译特性和宏；它也可能间接依赖其他库。库的版本一致不代表二进制一致，还要看架构、标准库或 CRT、构建类型、构建选项和编译器策略。

## 2. 现代 CMake：围绕目标写，而不是拼全局参数

下面是放在 `CMakeLists.txt` 项目声明之后的目标配置片段；完整消费工程见下一节。

```cmake
# CONFIG 模式读取依赖提供的包配置。
find_package(fmt CONFIG REQUIRED)
add_executable(app main.cpp)
target_compile_features(app PRIVATE cxx_std_23)
# 导入目标携带头文件、库和传递依赖，无需手工复制 -I、-L 参数。
target_link_libraries(app PRIVATE fmt::fmt)
```

| 概念 | 用法 |
|---|---|
| `PRIVATE` | 目标自己使用；例如实现中用 fmt，公开头文件不引用 fmt 类型 |
| `PUBLIC` | 目标自己使用，也传递给使用者；例如公开头文件包含另一个库的头文件 |
| `INTERFACE` | 只对使用者生效；例如头文件库的包含路径与编译要求（使用要求，usage requirements） |
| `STATIC` / `SHARED` | 分别生成静态库或共享库；需要可切换时，可不指定类型并明确 `BUILD_SHARED_LIBS` 政策 |
| `OBJECT` / `INTERFACE` 库 | 前者管理对象文件；后者适合只传递 usage requirements，不生成常规库二进制 |

静态库的 `PRIVATE` 依赖也可能作为**链接要求**传给最终消费方，因为归档阶段并没有把依赖链接进去。不要因此把所有头文件路径、宏和警告都改成 `PUBLIC`。项目特有的 `-Werror` 不应传播给下游。

`find_package(Foo CONFIG REQUIRED)` 查找已提供的包配置；`MODULE` 模式查找 `FindFoo.cmake`。`CMAKE_PREFIX_PATH` 通常给安装前缀，`Foo_DIR` 则指向包含 `FooConfig.cmake` 的目录。两者不是给 `#include` 用的路径。优先链接包提供的 `Foo::Foo` 之类导入目标，它们能携带传递依赖；不要到处复制 `-I`、`-L`。

## 3. Conan 2 与 vcpkg：同一个 fmt 用法，两条接入路径

两者选其一，在**独立练习项目**中尝试，不是修改 `learn_cpp` 依赖的步骤。以下外部依赖示例需要相应客户端和可访问的 registry/remote。选择的包管理器负责解析和准备依赖，CMake 负责消费它提供的导入目标。

在准备放置实验的目录执行；`hello-fmt` 应尚不存在：

```bash
mkdir hello-fmt
cd hello-fmt
```

本节后续命令都在 `hello-fmt/` 执行。创建 `main.cpp`：

```cpp
#include <fmt/format.h>

int main()
{
    fmt::print("answer = {}\n", 42);
}
```

在同一目录创建 `CMakeLists.txt`，以下为完整文件。Conan 和 vcpkg 两条路径共用这个消费工程：

```cmake
cmake_minimum_required(VERSION 3.21)
project(hello_fmt LANGUAGES CXX)

find_package(fmt CONFIG REQUIRED)
add_executable(app main.cpp)
target_compile_features(app PRIVATE cxx_std_23)
set_target_properties(app PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
target_link_libraries(app PRIVATE fmt::fmt)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic)
endif()
```

### Conan 2

保存为 `conanfile.txt`：

```ini
[requires]
fmt/11.0.2

# 为 CMake 生成依赖包配置与工具链设置。
[generators]
CMakeDeps
CMakeToolchain
```

```bash
conan profile detect     # 仅在没有默认 profile 时初始化；已有配置先检查
conan install . -of build/conan -pr:h default -pr:b default \
  -s:h build_type=Release -s:h compiler.cppstd=23 --build=missing
cmake -S . -B build/from-conan -G 'Unix Makefiles' \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/build/conan/conan_toolchain.cmake"
cmake --build build/from-conan
./build/from-conan/app
```

profile（配置档案）描述操作系统、架构、编译器、标准库和构建类型。host profile 对应目标产物，build profile 对应构建时运行工具的机器；自动探测结果应先核对。

`CMakeDeps` 生成供 `find_package()` 查找的配置，`CMakeToolchain` 向 CMake 写入一致的构建设置。示例用单配置生成器；Visual Studio 等多配置生成器要使用对应的配置和依赖设置。`--build=missing` 允许在没有合适预编译包时从源码构建。

团队在 CI 显式使用 `-pr:h`（目标产物）和 `-pr:b`（构建机上的工具）并核对配置。可用 `conan lock create . --lockfile-out=conan.lock` 捕获当前解析结果；后续用 `--lockfile=conan.lock` 消费。创建和消费应使用目标场景对应的 profiles/settings。锁文件固定依赖的版本/recipe revision 约束，**不代替** profile、编译器、二进制缓存或产物校验。

### vcpkg manifest

保存为 `vcpkg.json`。先声明直接依赖，再从实际使用的 Git checkout 生成 baseline：

```json
{
  "name": "hello-fmt",
  "version-string": "0.1.0",
  "dependencies": ["fmt"]
}
```

JSON 文件使用严格语法，不添加注释。`dependencies` 声明直接依赖。
`VCPKG_ROOT` 必须指向通过 Git 克隆且已 bootstrap 的 vcpkg。本例选择 ports 2025.01.13 作为版本背景；实际生成 baseline 与安装结果须以运行验证为准。

```bash
"$VCPKG_ROOT/vcpkg" x-update-baseline --add-initial-baseline
```

完成后，manifest 会增加实际 checkout 对应的 `builtin-baseline`。审阅并提交这个字段；不要从另一台机器复制不对应当前 registry 的哈希。
macOS 的 fmt port 还需要 pkg-config 处理元数据，应先准备相应工具。

```bash
# VCPKG_ROOT 指向已 bootstrap 的 vcpkg；arm64-osx 用于 Apple Silicon。
cmake -S . -B build/from-vcpkg -G 'Unix Makefiles' \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
  -DVCPKG_TARGET_TRIPLET=arm64-osx
cmake --build build/from-vcpkg
./build/from-vcpkg/app
```

Manifest 模式下，这个 toolchain 初始化依赖并把结果接入 CMake。`triplet` 决定目标架构、库链接方式等配置；交叉构建还要考虑 host triplet。baseline 为 registry 中的库设定默认版本下限；`version>=` 可上调单项下限，`overrides` 可强制选择某个版本。**baseline 不等于独立锁文件**；还要固定 vcpkg 版本、registry、manifest、triplet 及构建环境。

### 依赖升级怎么做

1. 在项目的 manifest/recipe 中显式声明直接依赖；不要依赖机器上恰好已安装的版本。
2. 锁住可复现的输入：依赖解析约束、registry/recipe、包配置、编译器/SDK 和生成器。
3. 升级时单独提交 manifest 和锁定信息；看传递依赖、许可、安全公告与 ABI 变化。
4. 用无预热缓存的 CI 重新拉取、构建、测试；另跑一次安装后下游消费。二进制缓存是提速，不是依赖规范。

## 4. 实验：用 CMake 把小库发布给下游

这个实验无需联网或第三方库。它创建生产者与消费者两个独立 CMake 工程，先安装库，再移动安装前缀并构建消费者。

在准备存放实验的目录执行；后续命令在新建的 `tour-package/` 内运行：

```bash
mkdir tour-package
cd tour-package
mkdir -p producer/include producer/src consumer
```

目录结构：

```text
producer/
  CMakeLists.txt
  TourMathConfig.cmake.in
  include/tour_math.hpp
  src/tour_math.cpp
  src/test.cpp
consumer/
  CMakeLists.txt
  main.cpp
```

`producer/include/tour_math.hpp`：

```cpp
#pragma once

// 库对外提供的接口；调用者保证 value 小于 int 的最大值。
int add_one(int value);
```

`producer/src/tour_math.cpp`：

```cpp
#include "tour_math.hpp"

int add_one(int value)
{
    return value + 1;
}
```

`producer/src/test.cpp`：

```cpp
#include "tour_math.hpp"

int main()
{
    // 通过退出状态报告结果，Release 下也会执行检查。
    return add_one(41) == 42 ? 0 : 1;
}
```

`producer/TourMathConfig.cmake.in`：

```cmake
# 配置时由 CMakePackageConfigHelpers 展开为包初始化代码。
@PACKAGE_INIT@
# 相对于安装后的配置文件读取导出的目标，支持移动安装前缀。
include("${CMAKE_CURRENT_LIST_DIR}/TourMathTargets.cmake")
```

`producer/CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.21)
project(TourMath VERSION 1.0.0 LANGUAGES CXX)
include(CTest)
# 提供生成可迁移包配置和版本文件的函数。
include(CMakePackageConfigHelpers)

add_library(tour_math STATIC src/tour_math.cpp)
# 实现采用 C++23，库的公共消费政策声明支持 C++11 及以后标准。
target_compile_features(tour_math PRIVATE cxx_std_23 INTERFACE cxx_std_11)
set_target_properties(tour_math PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
# 构建时使用源码目录；安装后只暴露相对安装前缀的 include 目录。
target_include_directories(tour_math PUBLIC
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  "$<INSTALL_INTERFACE:include>")
if(BUILD_TESTING)
  add_executable(smoke src/test.cpp)
  target_link_libraries(smoke PRIVATE tour_math)
  target_compile_features(smoke PRIVATE cxx_std_23)
  set_target_properties(smoke PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
  add_test(NAME smoke COMMAND smoke)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(tour_math PRIVATE -Wall -Wextra -Wpedantic)
    if(BUILD_TESTING)
        target_compile_options(smoke PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()

set(package_dir lib/cmake/TourMath)
# 从 .in 模板生成安装后供 find_package 使用的配置。
configure_package_config_file(TourMathConfig.cmake.in
  "${CMAKE_CURRENT_BINARY_DIR}/TourMathConfig.cmake"
  INSTALL_DESTINATION "${package_dir}")
# 版本匹配政策与 ABI 兼容性是两件事。
write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/TourMathConfigVersion.cmake"
  COMPATIBILITY SameMajorVersion)
# 把库加入导出集合，并安装它的二进制与公开头文件。
install(TARGETS tour_math EXPORT TourMathTargets ARCHIVE DESTINATION lib)
install(FILES include/tour_math.hpp DESTINATION include)
# 下游将通过 TourMath::tour_math 引用导出的目标。
install(EXPORT TourMathTargets NAMESPACE TourMath:: DESTINATION "${package_dir}")
install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/TourMathConfig.cmake"
  "${CMAKE_CURRENT_BINARY_DIR}/TourMathConfigVersion.cmake"
  DESTINATION "${package_dir}")

# 下一章使用这些安装规则生成 TGZ 分发包。
set(CPACK_GENERATOR TGZ)
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_FILE_NAME "tour-math-${PROJECT_VERSION}")
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY OFF)
include(CPack)
```

`consumer/CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.21)
project(UseTourMath LANGUAGES CXX)
# 从安装前缀查找包，而不是引用 producer 的源码或构建目录。
find_package(TourMath 1.0 CONFIG REQUIRED)
add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE TourMath::tour_math)
target_compile_features(consumer PRIVATE cxx_std_23)
set_target_properties(consumer PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(consumer PRIVATE -Wall -Wextra -Wpedantic)
endif()
```

`consumer/main.cpp`：

```cpp
#include <tour_math.hpp>
#include <iostream>

int main()
{
    std::cout << "answer = " << add_one(41) << '\n';
}
```

文件准备好后，在 `producer/` 与 `consumer/` 的共同父目录执行：

```bash
cmake -S producer -B build-producer -DCMAKE_BUILD_TYPE=Release
cmake --build build-producer
ctest --test-dir build-producer --output-on-failure
cmake --install build-producer --prefix "$PWD/stage"
# 移动安装树后重新配置下游，检查导出配置是否仍可用。
mv stage relocated
cmake -S consumer -B build-consumer -DCMAKE_PREFIX_PATH="$PWD/relocated"
cmake --build build-consumer
./build-consumer/consumer
```

```text
answer = 42
```

程序输出 `answer = 42`。`TourMath::tour_math` 是 CMake 的导入目标名，不是 C++ 命名空间；头文件中的 `add_one()` 仍是全局函数。

`BUILD_INTERFACE` 使用源码目录，`INSTALL_INTERFACE` 使用相对安装前缀的包含目录。移动安装树后重新构建消费者，是检查这条边界的直接方法。
本例声明支持 C++11 及以后的消费标准，并独立选择实现的 C++23 模式。

`SameMajorVersion` 是版本匹配政策，不自动证明 ABI 兼容。若导出目标引用了外部导入目标，包配置还应通过 `CMakeFindDependencyMacro` / `find_dependency()` 恢复依赖。
正式工程可使用 `GNUInstallDirs` 选择安装目录，而本例固定 `lib/`，让路径更易观察。

## 5. 配置可复用：Presets、交叉编译和其他构建系统

| 选择 | 怎么用 |
|---|---|
| CMake Presets | `CMakePresets.json` 提交共享配置；`CMakeUserPresets.json` 保存个人路径、不提交。用独立 `binaryDir` 隔离编译器、构建类型和平台 |
| 单配置 / 多配置 | 普通 Ninja/Make 在配置时用 `CMAKE_BUILD_TYPE`；Visual Studio/Xcode/Ninja Multi-Config 在构建和安装时用 `--config`、CTest 用 `-C` |
| toolchain file | 首次配置时传 `--toolchain` 或 `-DCMAKE_TOOLCHAIN_FILE=...`。描述编译器、目标平台、sysroot 和查找策略；不要先配置原生环境再在同一目录切换 |
| 构建机工具 vs 目标库 | 交叉编译如 x86_64 → ARM Linux，`protoc` 等生成器在构建机运行，生成代码链接目标架构库。sysroot 应是目标依赖，不能混入 host 包 |
| Autotools | 常见旧 Unix 库：`configure` 探测环境并生成 Makefile。先看发行版包或项目说明，不假定仓库已生成 `configure` |
| Meson | 用 `meson.build` 描述目标，常以 Ninja 执行；`meson setup`、`meson compile`、`meson test` 分工 |
| Bazel | 使用 `BUILD` 规则显式描述依赖，可配沙箱、远程缓存/执行；适合大单仓、多语言，需额外维护规则与工具链 |
| Blade | `BLADE_ROOT` 定义工作区，目录下的 `BUILD` 声明目标与依赖；支持条件和语法以实际版本为准。公开上游还有 [vcpkg 接入](https://github.com/blade-build/blade-build/blob/master/doc/en/build_rules/vcpkg.md)，需在 `vcpkg_config` 中声明端口，不是 Bazel 的 Bzlmod |
| MSBuild / Visual Studio | `.vcxproj` 等项目输入由 MSBuild 构建；也可由 CMake 的 Visual Studio 生成器产生后端项目 |

下面是 Linux x86_64 → Linux AArch64 的工具链文件示意，保存为 `cmake/linux-aarch64.cmake`。前提是有匹配的交叉编译器和目标 sysroot；路径需按 SDK 调整。本机未执行这个交叉构建。

```cmake
# 描述目标系统和编译器，而不是当前运行 CMake 的主机。
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)
# 头文件和库来自目标 SDK。
set(CMAKE_SYSROOT /opt/aarch64-sdk/sysroot)
# 构建工具在主机运行；库、头文件与包只从目标环境查找。
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
```

```bash
cmake -S . -B build/aarch64 --toolchain cmake/linux-aarch64.cmake
cmake --build build/aarch64
```

`try_compile()` 测试目标能否编译或链接；`try_run()` 还要执行目标产物。交叉环境要分别处理：必要时使用受支持的模拟器、预填检测结果，或在目标机运行，不能靠跳过链接来解决运行问题。

## 继续阅读

消费包时检查来源、配置和导入目标；发布库时检查安装树、导出目标与独立消费者。
下一章将这些操作收敛为[可重复的构建、测试与分发入口](05-project-maintenance-and-release.md)。
本轮运行环境、baseline 生成与未运行的交叉编译分支见[验证记录](VALIDATION.md)。
完整的生产者与消费者源码也放在[配套实验](../../examples/toolchain/tour-package/README.md)，供独立阅读或复制。

参考：[CMake 构建系统](https://cmake.org/cmake/help/latest/manual/cmake-buildsystem.7.html) · [CMake 包](https://cmake.org/cmake/help/latest/manual/cmake-packages.7.html) · [Conan CMakeDeps](https://docs.conan.io/2/reference/tools/cmake/cmakedeps.html) · [Conan 锁文件](https://docs.conan.io/2/tutorial/versioning/lockfiles.html) · [vcpkg 版本解析](https://learn.microsoft.com/en-us/vcpkg/users/versioning) · [交叉工具链](https://cmake.org/cmake/help/latest/manual/cmake-toolchains.7.html)。

[目录](README.md) · [上一章](03-compilation-linking-and-abi.md) · [下一章](05-project-maintenance-and-release.md)
