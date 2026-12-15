# 05 Ninja：从 build.ninja 开始

Ninja 读取 `build.ninja`，按照目标和依赖执行命令。
先手写一个最小配置，理解规则；工程规模增大后，再让 CMake 或 Meson 生成配置。

以下原生示例使用已有的[公共练习源码](../../examples/toolchain-basics/README.md)。
先从仓库根目录进入 `examples/toolchain-basics`，后续命令在该目录执行。
前提是 `ninja` 和 `clang++` 已安装并能从 PATH 找到。

## 1. 最小配置：编译一个文件

公共练习的 `hello.cpp` 是完整程序，最低需要 C++11，本系列按 C++23 编译：

```cpp
#include <iostream>

int main()
{
    std::cout << "hello\n";
}
```

在它旁边保存以下完整的 **`build.ninja`**，项目已提供[对应文件](../../examples/toolchain-basics/build.ninja)：

```ninja
cxx = clang++
cxxflags = -std=c++23 -Wall -Wextra -Wpedantic -g -O0
builddir = build/ninja-manual

rule cxx_link
  command = $cxx $cxxflags $in -o $out
  description = CXX $out

build build/ninja-manual/hello: cxx_link hello.cpp

default build/ninja-manual/hello
```

构建并运行：

```bash
cd examples/toolchain-basics
ninja --version
mkdir -p build/ninja-manual
ninja
./build/ninja-manual/hello
```

程序输出：

```text
hello
```

`ninja` 默认读取当前目录的 `build.ninja`。
这份配置只有一个构建动作：把 `hello.cpp` 编译并链接为 `build/ninja-manual/hello`。

## 2. 逐项读配置

| 写法 | 含义 |
|---|---|
| `cxx = clang++` | 定义变量，选择本例调用的 C++ 驱动 |
| `cxxflags = ...` | 定义编译参数；变量名由配置作者选择 |
| `rule cxx_link` | 定义可复用的命令规则，还没有指定具体输入输出 |
| `command = ...` | 执行该规则时运行的命令 |
| `description = ...` | 非详细模式下显示的构建说明 |
| `build 输出: 规则 输入` | 声明一次构建动作，以及它的依赖 |
| `default 输出` | 不传目标参数时，选择这个目标 |
| `$cxx`、`$cxxflags` | 引用自定义变量 |
| `$in` | 本次动作的显式输入；这里是 `hello.cpp` |
| `$out` | 本次动作的输出；这里是 `build/ninja-manual/hello` |

规则中的字段使用缩进，本例为两个空格，不要求 Makefile 的 Tab 配方格式。
`builddir` 是 Ninja 的特殊变量，指定 `.ninja_log`、`.ninja_deps` 等内部记录的目录。
它不会给所有目标自动添加路径前缀，因此 `build` 行仍写出完整的输出路径。

## 3. 选择目标与观察增量构建

```bash
ninja build/ninja-manual/hello
ninja -v
ninja -n
```

| 参数 | 作用 |
|---|---|
| 目标路径 | 只构建该目标及其依赖 |
| `-v` | 显示实际执行的完整命令 |
| `-n` | 显示计划执行的动作，不构建 |
| `-j4` | 最多并行执行四个任务 |

第一次构建后，不改输入再次运行 `ninja`：

```text
ninja: no work to do.
```

修改 `hello.cpp` 后，会重新构建程序。
将 `cxxflags` 中的 `-O0` 改为 `-O2` 后，展开的命令改变，也会触发重建。
最小配置没有记录头文件依赖；接下来用分离编译和 depfile 补齐这一点。

## 4. 多文件：先编译对象，再链接

公共练习已经提供 `include/math.hpp`、`src/main.cpp` 和 `src/math.cpp`。
在同一目录保存以下完整的 **`build-multi.ninja`**，项目已提供[对应文件](../../examples/toolchain-basics/build-multi.ninja)：

```ninja
cxx = clang++
cxxflags = -std=c++23 -Wall -Wextra -Wpedantic -g -O0
builddir = build/ninja-multi

rule cxx
  command = $cxx $cxxflags -Iinclude -MMD -MF $out.d -c $in -o $out
  description = CXX $out
  depfile = $out.d
  deps = gcc

rule link
  command = $cxx $in -o $out
  description = LINK $out

build build/ninja-multi/main.o: cxx src/main.cpp
build build/ninja-multi/math.o: cxx src/math.cpp
build build/ninja-multi/hello: link build/ninja-multi/main.o build/ninja-multi/math.o

default build/ninja-multi/hello
```

```bash
mkdir -p build/ninja-multi
ninja -f build-multi.ninja -j4
./build/ninja-multi/hello
```

```text
answer = 42
```

`-f` 选择配置文件。`-c` 只编译对象文件；最后由 `link` 规则链接两个对象。
Ninja 根据链接动作声明的输入，保证两个对象先完成，不能依靠配置行的书写顺序安排执行。

### 头文件依赖

| 设置 | 用途 |
|---|---|
| `-Iinclude` | 让编译器找到 `math.hpp` |
| `-MMD` | 编译时输出用户头文件依赖 |
| `-MF $out.d` | 指定依赖文件，例如 `main.o.d` |
| `depfile = $out.d` | 告诉 Ninja 从哪个文件读取依赖 |
| `deps = gcc` | 指定 GCC 兼容的依赖格式；Clang 也能生成，不表示必须用 GCC |

Ninja 将依赖记录导入内部数据库后，通常会删除临时 `.d` 文件。
可使用下文的 `-t deps` 检查记录，不以 `.d` 是否仍在磁盘判断依赖是否生效。

```text
修改 src/math.cpp      → 重编 math.o，再链接 hello
修改 include/math.hpp → 重编 main.o 和 math.o，再链接 hello
没有修改              → 不执行构建命令
```

使用不同输出目录，让单文件例子与多文件例子各自保存产物和内部记录。

## 5. 查询规则与依赖

对多文件配置执行：

```bash
ninja -f build-multi.ninja -t targets
ninja -f build-multi.ninja -t query build/ninja-multi/hello
ninja -f build-multi.ninja -t commands build/ninja-multi/hello
ninja -f build-multi.ninja -t deps build/ninja-multi/main.o
ninja -f build-multi.ninja -d explain
```

`-t` 选择内置工具。`query` 看目标图中的输入和输出关系；`commands` 看所需命令。
`deps` 看已记录的头文件依赖，需要先完成一次构建。
`-d explain` 说明为什么需要重建，并实际执行构建。

## 6. 用 CMake 生成 Ninja 配置

理解原生配置后，可以让 CMake 根据目标声明生成更完整的规则。
以下仍在公共练习目录执行：

```bash
cmake -S . -B build/ninja -G Ninja \
  -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/ninja --parallel 4
./build/ninja/hello
```

```text
answer = 42
```

此时 CMake 将配置写到 `build/ninja/build.ninja`，不会覆盖练习根目录的手写文件。
也可以直接操作这个生成目录：

```bash
ninja -C build/ninja hello
ninja -C build/ninja -v hello
```

`-C` 先进入指定目录，再读取其中的配置。
`-G Ninja` 选择构建后端，`CMAKE_CXX_COMPILER` 才选择编译器。
修改生成工程时应改 `CMakeLists.txt` 并重新生成，避免手工修改生成的 `build.ninja`。

## 7. 常见错误

| 现象 | 检查 |
|---|---|
| 找不到 Ninja | 是否安装，终端与 VS Code 的 PATH 是否一致 |
| 找不到 `build.ninja` | 当前目录是否正确；其他文件名需用 `-f` |
| `unknown target 'hello'` | 手写例子的目标是 `build/ninja-manual/hello`；CMake 生成例子另有 `hello` 目标 |
| 修改头文件没有重编 | 是否配置 depfile，是否已完成第一次构建并记录依赖 |
| 更改命令后仍未按预期重建 | 检查正在使用哪份配置，以及变量展开后的命令 |
| CMake 提示生成器不匹配 | 使用新的构建目录，不在原 Makefiles 目录里换生成器 |

配置中的换行续写使用行尾 `$`，不使用 shell 的反斜杠续行。
本例路径不含空白；Ninja 文件中的空格可用 `$ ` 转义，命令参数还需正确处理 shell 引用。
Ninja Multi-Config 的配置选择规则见[CMake](04-cmake.md)。

## 验证与项目对应

本轮使用官方 Ninja 1.13.2 和 AppleClang 21.0.0，按 C++23 验证。
已验证两份手写配置的构建和运行、无修改时不重建、命令变化重建、头文件变化重建，以及 CMake 的 Ninja 后端构建和 CTest。
官方工具仅放在本次临时验证目录，没有进行全局安装；其他环境需自行准备 Ninja。

本项目书籍工程的既有构建方式见各版 README。
此次新增的是独立公共练习，没有验证第三版模块工程切换 Ninja 后的全部行为。

参考：[Ninja 手册](https://ninja-build.org/manual.html) · [Ninja 发行版](https://github.com/ninja-build/ninja/releases) · [CMake Ninja 生成器](https://cmake.org/cmake/help/latest/generator/Ninja.html)。
