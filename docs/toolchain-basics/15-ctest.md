# 15 CTest：注册并运行测试程序

CTest 是 CMake 配套的测试调度工具。
它启动测试程序、记录退出状态、汇总结果；测试检查什么，由程序自己决定。
最小练习不需要 GoogleTest 或其他测试框架。

## 1. 用退出状态检查结果

公共练习的[测试源码](../../examples/toolchain-basics/src/test_math.cpp)：

```cpp
#include "math.hpp"

int main()
{
    // 通过退出状态报告结果，Release 下也会执行检查。
    return add_one(41) == 42 && add_one(-1) == 0 ? 0 : 1;
}
```

此文件需要同时编译 `src/math.cpp`，并添加 `-Iinclude`。
测试通过时不打印内容，返回 `0`；检查失败时返回 `1`。
这里不使用会被 `NDEBUG` 关闭的 `assert`。

## 2. 在 CMake 中注册

下面是完整的最小 `CMakeLists.txt`，使用公共练习已有的头文件与两个源码。
若独立创建工程，应把 `include/math.hpp`、`src/math.cpp`、`src/test_math.cpp` 一起复制。

```cmake
cmake_minimum_required(VERSION 3.20)
project(MathTest LANGUAGES CXX)
include(CTest)

if(BUILD_TESTING)
    add_executable(hello_test src/math.cpp src/test_math.cpp)
    target_include_directories(hello_test PRIVATE include)
    target_compile_features(hello_test PRIVATE cxx_std_23)
    set_target_properties(hello_test PROPERTIES CXX_EXTENSIONS OFF)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(hello_test PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME hello.math COMMAND hello_test)
endif()
```

公共练习根目录的 CMake 文件还包含主程序和库；两种写法都已明确注册测试。

`include(CTest)` 默认提供 `BUILD_TESTING` 开关，并在启用时开启测试。
`add_test()` 注册运行规则，`add_executable()` 才声明要构建的测试程序。

## 3. 先构建再测试

独立工程中可以直接配置并执行，无需 Preset：

```bash
cmake -S . -B build/test -G 'Unix Makefiles' -DCMAKE_BUILD_TYPE=Debug
cmake --build build/test
ctest --test-dir build/test --output-on-failure
```

在[公共练习目录](../../examples/toolchain-basics/README.md)执行：

```bash
cmake --preset debug
cmake --build --preset debug --parallel 4
ctest --preset debug --output-on-failure
```

关键结果：

```text
100% tests passed out of 1
```

`--output-on-failure` 只在失败时显示测试输出。
CTest 的这套常用入口不会先自动构建程序；未构建的测试会找不到可执行文件。

## 4. 查看与筛选测试

```bash
ctest --test-dir build/debug -N
ctest --test-dir build/debug -R '^hello\.math$' --output-on-failure
ctest --test-dir build/debug -V
ctest --test-dir build/debug --parallel 4 --output-on-failure
ctest --test-dir build/debug --show-only=json-v1
```

| 参数 | 含义 |
|---|---|
| `-N` | 列出测试，不执行 |
| `-R` | 用正则筛选测试名 |
| `-V` | 显示测试命令、目录和输出 |
| `--parallel` | 并行执行；测试需避免共享可变文件 |
| `--show-only=json-v1` | 输出结构化测试信息，不执行 |

使用多配置生成器时加 `-C Debug`。
测试目录不对时可能列出零个测试，零个测试不是“功能都已验证”。

## 5. 工作目录与超时

以下可加在注册测试之后；`work` 位于构建目录：

```cmake
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/work")
set_tests_properties(hello.math PROPERTIES
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/work"
    TIMEOUT 10)
```

不同测试写文件时应分配各自目录。
程序输出 `passed` 不代表 CTest 一定通过；默认主要依据退出状态，并受测试属性影响。
不要设置 `WILL_FAIL` 或放宽通过条件来掩盖真实失败。

## 本项目中的位置

两版 CMake 为编号示例注册 CTest，并提供独立工作目录。
根任务 `C++: test all editions` 先构建，再测试两版。
运行当前示例的脚本还读取 CTest JSON，获得程序路径和工作目录；见[启动配置](19-vscode-launch.md)。

参考：[CTest 命令](https://cmake.org/cmake/help/latest/manual/ctest.1.html) · [add_test](https://cmake.org/cmake/help/latest/command/add_test.html) · [测试属性](https://cmake.org/cmake/help/latest/manual/cmake-properties.7.html#properties-on-tests)。
