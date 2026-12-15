# 06 Meson：用目标描述构建工程

Meson 使用 `meson.build` 声明目标，常见后端为 Ninja。
本轮使用临时安装的 Meson 和 Ninja 验证，工具版本与执行范围见[审查记录](REVIEW.md)。

## 1. 最小完整 meson.build

最小工程只需要 `hello.cpp` 和 `meson.build`，项目已经提供[练习目录](../../examples/toolchain-basics/meson-minimal)。
`hello.cpp` 输出 `hello`；配置文件完整内容如下：

第一条 `cd` 命令从仓库根目录开始，后续操作在公共练习目录执行。

```meson
project('hello', 'cpp',
  default_options : ['cpp_std=c++23', 'warning_level=3'])

executable('hello', 'hello.cpp')
```

```bash
cd examples/toolchain-basics
meson setup build/meson-minimal meson-minimal --buildtype=debug
meson compile -C build/meson-minimal
./build/meson-minimal/hello
```

```text
hello
```

`project()` 声明语言和默认选项，`executable()` 声明可执行目标。
Meson 的构建目录放在源目录之外。下面再扩展为库、程序和测试。

## 2. 准备最小工程

公共练习根目录已提供[完整 meson.build](../../examples/toolchain-basics/meson.build)，使用同目录的 `include/` 和 `src/`。
后续命令在公共练习根目录执行；无需手动复制源码。

```meson
project('toolchain-basics', 'cpp',
  default_options : ['cpp_std=c++23', 'warning_level=3'])

headers = include_directories('include')
math_lib = static_library('hello_math', 'src/math.cpp',
  include_directories : headers)
math_dep = declare_dependency(
  link_with : math_lib, include_directories : headers)

executable('hello', 'src/main.cpp', dependencies : math_dep)
math_test = executable('hello_test', 'src/test_math.cpp',
  dependencies : math_dep)
test('hello.math', math_test)
```

`declare_dependency()` 将链接库和公开包含目录组合起来，消费者不用重复写两份配置。
这里的测试使用自己的 `main()`，无需第三方测试框架。

## 3. 配置、构建、测试

### macOS：完整 native file

若 PATH 中的 GNU `ar` 优先于 Apple 工具，静态库可能被系统链接器拒绝。
项目提供 `meson-macos.ini`，明确选择本机编译与归档工具：

```ini
[binaries]
c = '/usr/bin/clang'
cpp = '/usr/bin/clang++'
ar = '/usr/bin/ar'
ranlib = '/usr/bin/ranlib'
```

```bash
meson setup build/meson --native-file meson-macos.ini --buildtype=debug
meson compile -C build/meson
meson test -C build/meson --print-errorlogs
./build/meson/hello
```

native file 描述构建本机程序的工具，不是交叉编译的 cross file。
Apple 归档流程还会执行 `ranlib` 建立符号索引，因此同时固定 `ar` 和 `ranlib`。
切换归档器也应使用新构建目录，避免已有探测结果缓存。

### 其他匹配的本机工具链

以上 macOS 配置与下面的通用入口选择一种首次配置；同一构建目录不能混用旧探测结果。

在公共练习根目录运行：

```bash
meson --version
meson setup build/meson --buildtype=debug
meson compile -C build/meson
meson test -C build/meson --print-errorlogs
./build/meson/hello
```

程序输出 `answer = 42`，对应的测试使用退出状态报告结果。
`setup` 创建构建目录，`compile` 构建，`test` 执行注册的测试。

## 4. 常用操作

```bash
meson compile -C build/meson hello
meson compile -C build/meson -v
meson configure build/meson
meson introspect --targets build/meson
meson setup build/meson-release --buildtype=release
```

| 操作 | 用途 |
|---|---|
| 指定 `hello` | 只构建该目标及依赖 |
| `-v` | 查看完整构建命令 |
| `configure` | 查看构建选项 |
| `introspect --targets` | 以机器可读形式查看目标信息 |
| 独立 Release 目录 | 避免把调试与发布产物混在一起 |

第一次配置时指定编译器：

```bash
CXX=clang++ meson setup build/meson-clang --buildtype=debug
```

`CXX` 不会让已有构建目录自动换编译器。
需要重新配置项目选项时使用 `meson setup --reconfigure build/meson`；更换编译器建议新目录。

## 5. 依赖与编译数据库

第三方库通常用 `dependency('库名')` 发现，再传入目标的 `dependencies`。
发现路径取决于库提供的 pkg-config、CMake 元数据和项目配置。
找不到依赖时应检查安装和搜索路径。

Ninja 后端通常生成 `build/meson/compile_commands.json`。
clangd 可指向该目录，见[编译数据库](12-clangd.md)。
不要把 Meson 选项名直接复制为 CMake 的缓存变量，它们属于不同接口。

## 本项目中的位置

现有书籍工程使用 CMake。Meson 仅用于理解另一种目标描述方式。
此最小配置处理普通头文件工程，未声明书籍的标准库模块依赖。

参考：[Meson 快速入门](https://mesonbuild.com/Quick-guide.html) · [构建选项](https://mesonbuild.com/Builtin-options.html) · [依赖](https://mesonbuild.com/Dependencies.html)。
