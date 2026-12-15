# 11 pkg-config：读取已经安装的库参数

pkg-config 读取 `.pc` 元数据，返回头文件和链接参数。
它不下载库，也不编译项目。
本轮用 pkgconf 的兼容命令验证 `.pc` 查询和消费，见[审查记录](REVIEW.md)。
本篇本地练习从仓库根目录先执行 `cd examples/toolchain-basics`，之后使用同目录的源码和配置。

## 1. 查询一个已有库

前提：安装 pkg-config，以及提供 `.pc` 文件的开发包，例如 libcurl。

```bash
pkg-config --version
pkg-config --modversion libcurl
pkg-config --cflags libcurl
pkg-config --libs libcurl
pkg-config --exists libcurl
```

| 操作 | 返回内容 |
|---|---|
| `--modversion` | 库元数据中的版本 |
| `--cflags` | 包含目录和编译参数 |
| `--libs` | 库搜索路径和链接参数 |
| `--exists` | 通过退出状态判断是否可解析，不靠打印文字 |

返回结果与安装路径、平台和依赖有关，不能把网上某台机器的输出当成本机事实。
库的查询名来自 `.pc` 文件，不一定与包管理器的包名相同。

## 2. 用公共练习建立本地元数据

在[公共练习目录](../../examples/toolchain-basics/README.md)中创建静态库：

```bash
mkdir -p build/pkg
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Iinclude \
  -c src/math.cpp -o build/pkg/math.o
/usr/bin/ar rcs build/pkg/libhello_math.a build/pkg/math.o
```

macOS 若 PATH 中有不支持 Mach-O 的 GNU `ar`，改用 `/usr/bin/ar` 或匹配工具链的 `llvm-ar`。
项目已提供原生配置 [pkgconfig/hello_math.pc](../../examples/toolchain-basics/pkgconfig/hello_math.pc)，完整内容如下：

```text
prefix=${pcfiledir}/..
libdir=${prefix}/build/pkg
includedir=${prefix}/include

Name: hello_math
Description: Toolchain basics arithmetic example
Version: 0.1.0
Libs: -L${libdir} -lhello_math
Cflags: -I${includedir}
```

这些 `${...}` 由 pkg-config 解释，写文件时保留原样。
`pcfiledir` 是当前 `.pc` 所在目录。`prefix` 指向公共练习根目录，库放在 `build/pkg`，头文件放在 `include`。

## 3. 编译器消费参数

在同一练习目录执行；此命令示例假定路径不含空白：

```bash
export PKG_CONFIG_PATH="$PWD/pkgconfig"
pkg-config --cflags --libs hello_math
clang++ -std=c++23 -Wall -Wextra -Wpedantic \
  $(pkg-config --cflags hello_math) src/main.cpp \
  $(pkg-config --libs hello_math) -o build/pkg/hello
./build/pkg/hello
```

程序输出 `answer = 42`。元数据本身不编译或生成库，前面的归档命令必须先执行。
库参数放在使用它的对象或源文件之后，兼容依赖链接顺序的工具链。
需要稳健处理复杂路径时，优先通过 CMake 导入目标传递参数。

## 4. 接入 CMake

先完成第 2 节的静态库构建，并设置第 3 节的 `PKG_CONFIG_PATH`。
项目提供完整消费者 [pkgconfig/CMakeLists.txt](../../examples/toolchain-basics/pkgconfig/CMakeLists.txt)：

```cmake
cmake_minimum_required(VERSION 3.20)
project(PkgConfigBasics LANGUAGES CXX)

find_package(PkgConfig REQUIRED)
pkg_check_modules(HELLO_MATH REQUIRED IMPORTED_TARGET hello_math)
add_executable(hello ../src/main.cpp)
target_compile_features(hello PRIVATE cxx_std_23)
set_target_properties(hello PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(hello PRIVATE PkgConfig::HELLO_MATH)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(hello PRIVATE -Wall -Wextra -Wpedantic)
endif()
```

```bash
cmake -S pkgconfig -B build/pkg-consumer -G 'Unix Makefiles'
cmake --build build/pkg-consumer
./build/pkg-consumer/hello
```

`../src/main.cpp` 来自公共练习源码，库通过 `.pc` 导入，消费者没有重复编译 `math.cpp`。
`IMPORTED_TARGET` 将编译与链接参数组合成 `PkgConfig::HELLO_MATH`。

## 5. 常见错误与边界

| 现象 | 检查 |
|---|---|
| `Package ... was not found` | `.pc` 是否安装，查询名是否正确，搜索路径是否包含它 |
| pkg-config 能找到，链接器找不到库 | `.pc` 指向的二进制文件是否仍存在、架构是否匹配 |
| 静态链接缺传递依赖 | 查看 `--static --libs`，以及 `.pc` 的私有依赖声明 |
| 交叉编译误读本机库 | 设置目标 sysroot 和受控 `PKG_CONFIG_LIBDIR`，避免宿主元数据混入 |

`PKG_CONFIG_PATH` 增加搜索位置；`PKG_CONFIG_LIBDIR` 可以替换默认搜索目录。
二者作用不同。交叉编译还需关注 `PKG_CONFIG_SYSROOT_DIR`。

本项目书籍示例没有通过 pkg-config 查找依赖。

参考：[pkg-config 指南](https://people.freedesktop.org/~dbn/pkg-config-guide.html) · [CMake FindPkgConfig](https://cmake.org/cmake/help/latest/module/FindPkgConfig.html)。
