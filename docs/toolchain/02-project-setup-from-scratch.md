# 02 从零创建工程

本章用同一套源码比较直接编译、Make、Ninja、CMake、Meson、Bazel 和 Blade。所有主程序输出 `answer = 42`，测试用退出状态报告结果。

每种方式都提供完整配置。第一次学习可先完成直接编译和 CMake，再按需要比较其他工具。命令采用 macOS/Linux 终端、GCC/Clang 兼容选项和 C++23 模式；Windows 单独说明。

| 方式 | 需要什么 | 适用场景 |
|---|---|---|
| 直接调编译器 | C/C++ 编译器 | 一两个文件、验证语言特性 |
| 手写 Makefile | 编译器、Make | 小型 Unix 工程、学习构建依赖 |
| 手写 Ninja | 编译器、Ninja | 学习显式动作、命令变化和头文件依赖 |
| CMake | 编译器、CMake 3.21+、Make/Ninja 等后端 | 团队工程、跨平台、找包、测试和安装 |
| Meson | 编译器、Meson、通常还有 Ninja | 偏好简洁的目标描述，或接手已有 Meson 工程 |
| Bazel | 编译器、Bazel 或 Bazelisk | 大型单仓、多语言、集中管理构建规则与缓存 |
| Blade | 编译器、Blade、Ninja | 使用 Blade 的单仓，按细粒度目标维护原生代码 |

## 0. 创建公共源码

在准备存放练习项目的目录运行以下命令，`hello-toolchain` 应尚不存在。后续步骤都在新建的项目根目录执行。也可以为不同方式各复制一份源码。

```bash
mkdir hello-toolchain
cd hello-toolchain
mkdir include src
```

目录结构：

```text
hello-toolchain/
  include/
    math.hpp
  src/
    math.cpp
    main.cpp
    test_math.cpp
```

创建 `include/math.hpp`：

```cpp
#pragma once

// 头文件声明接口，函数定义放在独立的源文件中。
// 本例调用者保证 value 小于 int 的最大值，避免有符号溢出。
int add_one(int value);
```

创建 `src/math.cpp`：

```cpp
// 包含自己的头文件，便于编译器检查声明与定义是否一致。
#include "math.hpp"

int add_one(int value)
{
    return value + 1;
}
```

创建 `src/main.cpp`：

```cpp
#include "math.hpp"
#include <iostream>

int main()
{
    std::cout << "answer = " << add_one(41) << '\n';
}
```

创建 `src/test_math.cpp`：

```cpp
#include "math.hpp"

int main()
{
    // 退出状态为 0 表示检查通过，Release 下也不会跳过。
    return add_one(41) == 42 && add_one(-1) == 0 ? 0 : 1;
}
```

主程序由 `main.cpp` 和 `math.cpp` 两个翻译单元组成；测试替换主程序入口，并共享同一实现。
后续每种方式都从这组源码开始，不需要先运行其他构建方式。主程序始终使用 `main.cpp` 和 `math.cpp`；Ninja、CMake、Meson、Bazel 另展示测试入口，Make 和 Blade 在本章只构建主程序。

## 1. 直接调用编译器

```bash
mkdir -p build/direct
c++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/math.cpp -o build/direct/hello
./build/direct/hello
```

```text
answer = 42
```

`c++` 指向本机的默认 C++ 驱动，可先用 `c++ --version` 确认。这个命令每次处理所有输入文件；它不提供增量构建规则。

## 2. 手写 Makefile

在项目根目录创建 `Makefile`，内容如下。命令配方使用 Tab 缩进；注释和规则行不需要 Tab。

```makefile
CXXFLAGS += -std=c++23 -Wall -Wextra -Wpedantic
CPPFLAGS += -Iinclude
out := build/make
objects := $(out)/main.o $(out)/math.o

# 对象文件完成后再链接；库参数放在使用方对象之后。
$(out)/hello: $(objects)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

# 每个源文件生成一个对象文件，并记录它引用的头文件。
# 竖线后的目录是顺序依赖：先准备目录，但不因目录时间变化重编对象。
$(out)/%.o: src/%.cpp | $(out)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(out):
	mkdir -p $@

# 首次构建还没有 .d 文件，允许缺失；后续构建据此追踪头文件变化。
-include $(objects:.o=.d)

# run 是操作入口，不生成同名文件。
.PHONY: run
run: $(out)/hello
	./$(out)/hello
```

构建并运行：

```bash
make CXX=c++ run
```

`$@` 是当前目标，`$<` 是第一个依赖，`$^` 是去重后的普通依赖列表。`-MMD -MP` 让 GCC/Clang 驱动随对象文件生成头文件依赖。

第一次生成程序后，再执行 `make CXX=c++ run`，不改源码就只运行程序；`include/math.hpp` 的修改时间更新后，会重编引用它的对象文件。旧 Make 可能按秒比较时间，快速连续保存不一定被识别。这份 Makefile 也**不会**自动跟踪编译选项变化，换编译器或参数要用另一构建目录或清理本例产物。

## 3. 手写 build.ninja

使用同一组源码，在项目根目录创建 `build.ninja`：

```ninja
cxx = c++
cxxflags = -std=c++23 -Wall -Wextra -Wpedantic -g -O0
builddir = build/ninja-manual

rule cxx
  command = $cxx $cxxflags -Iinclude -MMD -MF $out.d -c $in -o $out
  description = CXX $out
  depfile = $out.d
  deps = gcc

rule link
  command = $cxx $in -o $out
  description = LINK $out

build build/ninja-manual/main.o: cxx src/main.cpp
build build/ninja-manual/math.o: cxx src/math.cpp
build build/ninja-manual/test_math.o: cxx src/test_math.cpp
build build/ninja-manual/hello: link build/ninja-manual/main.o build/ninja-manual/math.o
build build/ninja-manual/hello_test: link build/ninja-manual/test_math.o build/ninja-manual/math.o

default build/ninja-manual/hello build/ninja-manual/hello_test
```

```bash
mkdir -p build/ninja-manual
ninja -j4
./build/ninja-manual/hello
./build/ninja-manual/hello_test
```

`rule` 定义命令，`build` 声明动作的输入与输出。`$in`、`$out` 分别对应本次动作的显式输入和输出。
`depfile` 和 `deps = gcc` 让 Ninja 读取 GCC 兼容的头文件依赖格式，Clang 也能生成这种格式。
`builddir` 存放内部记录，不会自动给所有输出路径添加前缀。
`deps = gcc` 导入依赖后，临时 `.d` 文件通常会被删除；用 `ninja -t deps` 查看已经记录的依赖。

与这里的最小 Makefile 不同，Ninja 还记录展开后的命令变化。改变 `cxxflags` 后会重建相关产物；改变头文件会重编引用者，再重新链接。
Ninja 的规则字段使用空格缩进，不采用 Make 的 Tab 配方格式。

## 4. 用 CMake 创建库、程序和测试

把 `math.cpp` 建成静态库，程序和测试分别链接它。测试直接检查返回值，不依赖会被 `NDEBUG` 关闭的断言。

在项目根目录创建 `CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.21)
project(HelloToolchain LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 提供 BUILD_TESTING 开关，并在启用时开启测试。
include(CTest)

add_library(hello_math STATIC src/math.cpp)
# PUBLIC 让程序和测试获得库的包含目录与最低语言标准要求。
target_include_directories(hello_math PUBLIC include)
target_compile_features(hello_math PUBLIC cxx_std_23)

add_executable(hello src/main.cpp)
target_link_libraries(hello PRIVATE hello_math)
set(example_targets hello_math hello)

if(BUILD_TESTING)
    add_executable(hello_test src/test_math.cpp)
    target_link_libraries(hello_test PRIVATE hello_math)
    # add_test 只注册运行规则；测试程序仍需通过构建生成。
    add_test(NAME hello.math COMMAND hello_test)
    list(APPEND example_targets hello_test)
endif()

foreach(example_target IN LISTS example_targets)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(${example_target} PRIVATE -Wall -Wextra -Wpedantic)
    elseif(MSVC)
        target_compile_options(${example_target} PRIVATE /W4 /utf-8)
    endif()
endforeach()
```

配置、构建、测试并运行：

```bash
cmake -S . -B build/cmake -G 'Unix Makefiles' \
  -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/cmake --parallel 4
ctest --test-dir build/cmake --output-on-failure
./build/cmake/hello
```

`cmake -D名称=值` 设置配置变量，编译器的 `-D宏=值` 才是预处理宏。给源码设置宏应使用 `target_compile_definitions()`，不要混淆两层参数。

已装 Ninja 时，可将生成器改为 `-G Ninja`，并换成 `-B build/ninja`。不要在原构建目录直接换生成器。

### Windows：同一份 CMake 文件，改用 MSVC

以下是已安装 Visual Studio 2022 C++ 工具和 Windows SDK 时的 **PowerShell** 示例；不是本机实测结果。生成器名称要与实际安装匹配，可用 `cmake --help` 查阅。

```powershell
cmake -S . -B build/msvc -G 'Visual Studio 17 2022' -A x64
cmake --build build/msvc --config Debug
ctest --test-dir build/msvc -C Debug --output-on-failure
.\build\msvc\Debug\hello.exe
```

用 clangd 时，可在 Ninja/Make 的 CMake 构建目录生成编译数据库，随后明确告诉 clangd 去哪里找。例如项目根目录的 `.clangd`：

```yaml
CompileFlags:
  CompilationDatabase: build/cmake
```

VS Code 的 CMake Tools 用于配置、构建和选择运行目标，clangd 用于代码分析。构建目录从 `build/cmake` 改到 `build/ninja` 时也要更新上面的路径。Visual Studio 生成器不提供这种 CMake 编译数据库导出；Windows 上需要 clangd 时，可考虑在 MSVC 开发环境中使用支持导出的 Ninja 生成器。

## 5. 用 Meson 创建同一组目标

使用第 0 节的全部源码。需要 Meson 和 Ninja；编译器、归档器与目标平台必须配套。

在项目根目录创建 `meson.build`：

```meson
project('hello-toolchain', 'cpp', default_options : ['cpp_std=c++23', 'warning_level=3'])
headers = include_directories('include')
math_lib = static_library('hello_math', 'src/math.cpp',
  include_directories : headers)

# 将库与公开包含目录一起交给消费者，避免重复配置。
math_dep = declare_dependency(
  link_with : math_lib, include_directories : headers)
executable('hello', 'src/main.cpp', dependencies : math_dep)
math_test = executable('hello_test', 'src/test_math.cpp',
  dependencies : math_dep)
# test 注册已经声明的可执行目标。
test('hello.math', math_test)
```

配置、构建、测试并运行：

```bash
meson setup build/meson
meson compile -C build/meson
meson test -C build/meson --print-errorlogs
./build/meson/hello
```

`declare_dependency()` 将库及其包含路径一起传递给消费者。这里 Meson 负责生成规则，Ninja 执行规则。

## 6. 用 Bazel 声明库、程序和测试

本例固定 Bazel 7.4.1 与 rules_cc 0.1.1，使用 Bzlmod 解析规则依赖。需要联网访问 registry，并有已配置的 C++ 工具链。

在项目根目录创建 `MODULE.bazel`：

```starlark
module(name = "hello_toolchain", version = "0.1.0")
# 固定 C++ 构建规则的依赖版本。
bazel_dep(name = "rules_cc", version = "0.1.1")
```

在项目根目录创建 `BUILD.bazel`：

```starlark
load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_test")

cc_library(
    name = "hello_math",
    srcs = ["src/math.cpp"],
    hdrs = ["include/math.hpp"],
    # 消费者使用 math.hpp，不需要在 include 名称中保留 include/ 前缀。
    strip_include_prefix = "include",
)

cc_binary(
    name = "hello",
    srcs = ["src/main.cpp"],
    # 通过目标依赖获得头文件和链接库。
    deps = [":hello_math"],
)

cc_test(
    name = "hello_test",
    srcs = ["src/test_math.cpp"],
    deps = [":hello_math"],
)
```

创建 `.bazelversion`，供 Bazelisk 选择版本：

```text
7.4.1
```

创建 `.bazelrc`：

```text
build --cxxopt=-std=c++23
build --cxxopt=-Wall
build --cxxopt=-Wextra
build --cxxopt=-Wpedantic
build:macos --macos_minimum_os=11.0
```

macOS 构建命令加 `--config=macos`，本例最低系统版本为 11.0；其他部署目标按 SDK 支持情况调整。
Linux 不需要这个命名配置。直接调用 Bazel 时，仍需确认它与 `.bazelversion` 相符。

macOS 构建、测试并运行：

```bash
bazel build //:hello --config=macos
bazel test //:hello_test --config=macos
bazel run //:hello --config=macos
```

Linux 使用相同命令并去掉 `--config=macos`。该命名配置只设定 macOS 部署目标，不改变源码和目标图。

`//:hello` 表示根包中的 `hello` 目标。依赖用标签表达，不把编译器命令拼在规则中。`.bazelrc` 在本例统一选择 C++23。目标名属于当前包，编译器参数属于构建配置，两者不要混淆。

## 7. 用 Blade 构建同一份源码

这里的 Blade 指公开项目 [Blade Build System](https://github.com/blade-build/blade-build)，不是 Bazel 的别名。下面按公开上游的根配置、`cc_library` 和 `cc_binary` 接口编写；旧版或定制版先看 `blade --help`。需要安装 Blade、Ninja 和受支持的编译器。请把第 0 节的源码放到一个独立目录，避免 `BUILD` 与 Bazel 的 `BUILD.bazel` 混用。

需要公开上游 Blade、Ninja、Python 3.10+ 和 Clang。创建 `BLADE_ROOT`：

```python
cc_toolchain_config(kind='clang', ar='/usr/bin/ar')
cc_config(cxxflags=['-std=c++23', '-Wall', '-Wextra', '-Wpedantic'])
```

`/usr/bin/ar` 是本例的系统归档器，其他环境换成对应工具链的实际路径。旧版或定制版的配置接口应另行核对。
根配置用于选择工具链，目录中的 BUILD 用于声明目标；这两类文件承担不同职责。

创建 `BUILD`：

```python
cc_library(
    name = 'hello_math',
    srcs = ['src/math.cpp'],
    hdrs = ['include/math.hpp'],
    # 将包含目录传递给依赖此库的目标。
    export_incs = ['include'],
)
cc_binary(
    name = 'hello',
    srcs = ['src/main.cpp'],
    # 冒号前省略路径，表示当前目录的库目标。
    deps = [':hello_math'],
)
```

构建并运行：

```bash
blade build :hello
blade run :hello
```

`export_incs` 把包含目录传给依赖该库的目标；`deps = [':hello_math']` 表示依赖当前目录的库。Blade 的 `cc_test` 可交给 `blade test` 调度；公开版规则会自动链接项目配置的 GoogleTest 库。不要直接把 Bazel 的自带 `main()` 的测试和依赖设置原样搬过来，先核对当前 Blade 的 `cc_test` 与 `cc_test_config`。

### Bazel 与 Blade：工程里怎么读、怎么查

| 关注点 | Bazel | Blade（公开上游） |
|---|---|---|
| 仓库入口 | `MODULE.bazel`（Bzlmod）；旧项目还可见 `WORKSPACE` | `BLADE_ROOT` 是工作区根标记，也可写集中构建配置 |
| 目录规则 | `BUILD.bazel` 或 `BUILD`；规则文件语言是 Starlark | `BUILD`；使用 Blade 自有规则与参数 |
| 选择目标 | `bazel build //:hello`、`bazel test //:hello_test` | `blade build :hello`、`blade test //path/to/pkg:some_test` |
| 查依赖 | `bazel query 'deps(//:hello)'`；`cquery` 看配置后的目标，`aquery` 看实际构建动作 | `blade query --deps :hello` 查依赖；`--dependents` 查反向依赖 |
| 接入 clangd | 用项目选定的编译数据库提取器，再让 clangd 指向结果；`aquery` 可检查实际编译动作，但不直接生成 clangd 数据库 | 支持该接口的公开版可用 `blade dump --compdb --to-file=compile_commands.json :hello`；按构建配置导出 |
| 第三方依赖 | `bazel_dep` 声明 Bazel 模块；其他来源看仓库规则或模块扩展 | 先看本仓库已有规则、预编译库和集中配置；支持 vcpkg 的版本还可声明如 `vcpkg#fmt:fmt` |

两个工具的目标名看起来相似，但规则参数、可见性、外部依赖、工具链配置和测试运行约定不互通。迁移时应先逐个对齐目标的输入、公开头文件、依赖、宏、编译选项与测试数据，再对齐命令，不能只改文件名。

## 8. 从练习项目长成工程

1. **先建一个库目标、一个程序目标、一个冒烟测试。** 新代码按边界加入目标，不必先搭一整套目录。
2. **增加第三方库时选择一种主要来源。** 例如 CMake + Conan 或 CMake + vcpkg；先看[包管理对照](04-build-and-dependency-management.md#1-先认清依赖的来源)，不要让系统包和包管理器同时提供同名库。
3. **加可复用入口。** 把编译器选项、测试和发布配置收敛到 Presets；CI 使用同样的入口，至少测一次干净构建与安装产物。见[工程维护](05-project-maintenance-and-release.md)。
4. **要给下游使用时才加安装与导出。** 用[安装和下游实验](04-build-and-dependency-management.md#4-实验用-cmake-把小库发布给下游)验证 `find_package()`，而不是要求用户复制你的 `include` 和 `.a` 路径。

纯 C 项目用 `cc` 和 `.c`，CMake 中将 `LANGUAGES CXX` 改为 `LANGUAGES C`，编译要求改用如 `c_std_17`，输出可用 `printf`。C 和 C++ 混编时，两种源文件各按自己的语言编译，共享声明的 C 头文件用 `__cplusplus` 保护 `extern "C"`；参见[链接实验](03-compilation-linking-and-abi.md#2-实验文本头文件对象文件静态库共享库)。

初始化 Git 时，提交源码、构建描述和共享配置；忽略 `build/`、`bazel-*` 生成的链接、用户级 Presets 和本地缓存。对 Bazel 项目按团队政策提交 `MODULE.bazel.lock`；避免用过宽的忽略规则把项目的 Bazel 配置文件一起过滤掉。

## 继续阅读

七种方式为同一主程序描述输入与依赖，测试入口则按各工具的约定单独声明。配置语言、工具链管理和测试约定不能直接互换。迁移时先对齐目标图，再比较命令。
下一章用[静态库和共享库实验](03-compilation-linking-and-abi.md)解释编译之后的链接与加载。
实际执行环境与覆盖范围见[验证记录](VALIDATION.md)。

参考：[CMake 教程](https://cmake.org/cmake/help/latest/guide/tutorial/index.html) · [Meson 快速入门](https://mesonbuild.com/Quick-guide.html) · [Ninja 手册](https://ninja-build.org/manual.html) · [Bazel C++ 教程](https://bazel.build/start/cpp) · [Blade 规则](https://github.com/blade-build/blade-build/blob/master/doc/en/build_rules/cc.md)。

[目录](README.md) · [上一章](01-toolchain-overview.md) · [下一章](03-compilation-linking-and-abi.md)
