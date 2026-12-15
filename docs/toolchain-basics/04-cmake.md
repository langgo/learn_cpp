# 04 CMake：声明目标，配置并构建工程

CMake 用 `CMakeLists.txt` 描述程序、库和依赖，再生成 Make 或 Ninja 等工具的构建规则。
初学时先区分三个动作：**配置、构建、运行**。

## 1. 最小完整 CMakeLists.txt

先构建一个 `hello.cpp`。源码见[单文件练习](../../examples/toolchain-basics/cmake-minimal/hello.cpp)，目录只需要这两个文件：

```text
cmake-minimal/
  hello.cpp
  CMakeLists.txt
```

以下为完整 `CMakeLists.txt`，可以直接保存使用：

```cmake
cmake_minimum_required(VERSION 3.20)
project(Hello LANGUAGES CXX)

add_executable(hello hello.cpp)
target_compile_features(hello PRIVATE cxx_std_23)
set_target_properties(hello PROPERTIES CXX_EXTENSIONS OFF)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(hello PRIVATE -Wall -Wextra -Wpedantic)
elseif(MSVC)
    target_compile_options(hello PRIVATE /W4)
endif()
```

从仓库根目录进入公共练习，再配置、构建并运行：

```bash
cd examples/toolchain-basics
cmake -S cmake-minimal -B build/cmake-minimal -G 'Unix Makefiles' -DCMAKE_BUILD_TYPE=Debug
cmake --build build/cmake-minimal
./build/cmake-minimal/hello
```

```text
hello
```

`add_executable()` 声明目标，其他语句指定语言模式和警告。
这是完整的单文件工程；后面的公共练习再加入库、测试与安装规则。

## 2. 从公共练习开始

在[公共练习目录](../../examples/toolchain-basics/README.md)运行：

```bash
cmake -S . -B build/cmake -G 'Unix Makefiles' \
  -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/cmake --parallel 4
./build/cmake/hello
```

```text
answer = 42
```

| 命令 | 作用 |
|---|---|
| `cmake -S . -B build/cmake` | 读取源码目录，向构建目录写配置和生成文件 |
| `cmake --build build/cmake` | 调用后端构建工具 |
| `./build/cmake/hello` | 运行程序，CMake 不会自动代替这一步 |

构建文件与源码分离。首次配置前无需手工创建构建目录。

## 3. 读懂目标声明

[完整 CMakeLists.txt](../../examples/toolchain-basics/CMakeLists.txt)还包含测试、警告和安装规则。
以下片段说明核心依赖，需要放在完整文件的项目声明之后：

```cmake
add_library(hello_math STATIC src/math.cpp)
target_include_directories(hello_math PUBLIC include)
target_compile_features(hello_math PUBLIC cxx_std_23)
set_target_properties(hello_math PROPERTIES CXX_EXTENSIONS OFF)

add_executable(hello src/main.cpp)
target_link_libraries(hello PRIVATE hello_math)
set_target_properties(hello PROPERTIES CXX_EXTENSIONS OFF)
```

文件首部为：

```cmake
cmake_minimum_required(VERSION 3.20)
project(ToolchainBasics VERSION 0.1.0 LANGUAGES CXX)
```

| 声明 | 含义 |
|---|---|
| `add_library(... STATIC ...)` | 将实现编译成静态库 |
| `add_executable()` | 声明可执行目标 |
| `target_include_directories()` | 为目标及其使用者配置头文件搜索目录 |
| `target_compile_features(... cxx_std_23)` | 要求至少采用 C++23 模式；不检查所有库特性是否实现 |
| `target_link_libraries()` | 声明链接依赖，并接收依赖的使用要求 |
| `CXX_EXTENSIONS OFF` | 选择 ISO 模式，避免默认采用 `gnu++23` 模式 |

`PUBLIC` 对目标自己和使用者生效；`PRIVATE` 只用于自身的使用要求；`INTERFACE` 只传给使用者。
静态库的私有链接依赖仍可能传到最终链接阶段，见[依赖管理专题](../toolchain/04-build-and-dependency-management.md)。

## 4. 常用命令

```bash
cmake --build build/cmake --target hello
cmake --build build/cmake --verbose
ctest --test-dir build/cmake --output-on-failure
cmake --install build/cmake --prefix "$PWD/stage"
./stage/bin/hello
```

`--target` 选择目标，`--verbose` 查看实际编译和链接参数。
`ctest` 运行已经构建的测试；`--install` 按 `install()` 规则安装已生成的文件。
安装前先构建，不能把安装命令当成构建命令。

## 5. 编译器与配置类型

第一次配置时选择编译器：

```bash
cmake -S . -B build/clang -G 'Unix Makefiles' \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug
cmake -S . -B build/release -G 'Unix Makefiles' -DCMAKE_BUILD_TYPE=Release
```

`-D名称=值` 设置 CMake 缓存变量，不是给 C++ 增加预处理宏。
源码中的宏应通过 `target_compile_definitions()` 等方式配置。

| 生成器 | 配置类型怎么选 |
|---|---|
| Unix Makefiles、普通 Ninja | 配置时用 `CMAKE_BUILD_TYPE`，通常每种配置一个目录 |
| Visual Studio、Xcode、Ninja Multi-Config | 构建时用 `--config Debug`，测试时用 `-C Debug` |

换编译器、生成器或工具链时使用新构建目录，避免继承旧 `CMakeCache.txt`。

## 6. 常见错误

| 现象 | 检查 |
|---|---|
| 根目录找不到 `CMakeLists.txt` | 本项目的 CMake 工程位于两版子目录；公共练习也独立 |
| CMake 配置成功，编译失败 | 查看实际编译诊断；配置成功只说明规则生成成功 |
| `No rule to make target` | 目标名、源文件是否存在、是否需要重新配置 |
| 更改文件后补全仍用旧参数 | 重新生成编译数据库，再重启语言服务器 |

## 本项目中的位置

两版 CMake 为编号示例注册目标和 CTest 测试。
第三版还用自定义命令构建模块，普通 `add_executable()` 片段不能覆盖其全部行为。
真实入口见[第一版](../../a-tour-of-cpp-1st-edition/CMakeLists.txt)和[第三版](../../a-tour-of-cpp-3rd-edition/CMakeLists.txt)。

参考：[CMake 教程](https://cmake.org/cmake/help/latest/guide/tutorial/index.html) · [构建系统手册](https://cmake.org/cmake/help/latest/manual/cmake-buildsystem.7.html)。
