# 08 Blade：从 BLADE_ROOT 和 BUILD 开始

本篇指公开的 [Blade Build System](https://github.com/blade-build/blade-build)。
它用 `BLADE_ROOT` 标识工作区，用目录中的 `BUILD` 声明目标。
公司定制版、旧版与公开上游可能有差异，先核对本仓库使用的版本。

## 1. 最小完整工程

项目提供[独立 Blade 练习](../../examples/toolchain-basics/blade)：

```text
blade/
  hello.cpp
  BLADE_ROOT
  BUILD
```

`hello.cpp` 使用 `<iostream>` 输出 `hello`。
完整 `BLADE_ROOT` 如下；`cc_toolchain_config` 按本轮核对的公开上游接口编写：

```python
cc_toolchain_config(kind='clang', ar='/usr/bin/ar')

cc_config(
    cxxflags=['-std=c++23', '-Wall', '-Wextra', '-Wpedantic'],
)
```

完整 `BUILD`：

```python
cc_binary(
    name='hello',
    srcs=['hello.cpp'],
)
```

这里的 `/usr/bin/ar` 用于 macOS/Linux 的系统归档器；其他环境按真实工具链调整。
本机曾因 PATH 优先选择 GNU ar，导致 Mach-O 链接失败，因此显式固定。
需要 Blade、Ninja、受支持的 Python 和 Clang 工具链。
本轮公开上游的启动脚本要求 Python 3.10 或更新版本。

下面从仓库根目录进入 Blade 练习，后续命令都在该工作区执行。

```bash
cd examples/toolchain-basics/blade
blade --help
blade build :hello
blade run :hello
```

预期程序输出：

```text
hello
```

## 2. 根配置与目标配置

| 位置或字段 | 用途 |
|---|---|
| `BLADE_ROOT` | 标识根目录，并保存集中构建设置 |
| `cc_toolchain_config(kind='clang', ar='/usr/bin/ar')` | 选择 Clang 家族工具链，并固定系统归档器 |
| `cc_config(cxxflags=...)` | 设置 C++ 编译参数 |
| `BUILD` | 声明当前目录的目标 |
| `cc_binary` | 声明可执行文件 |
| `name`、`srcs` | 声明目标名和源码输入 |

从空目录开始时，支持该命令的上游可用 `blade init` 生成根标记配置。
已有 `BLADE_ROOT` 时先读取，不使用 `--force` 覆盖。
本例已提供根配置，无需先运行 init。
若版本不支持 `cc_toolchain_config`，按该版本的编译器配置接口调整，不把 Bazel 参数直接搬进来。

## 3. 多文件与库依赖

练习的 `multi/` 已包含源码和[完整 BUILD](../../examples/toolchain-basics/blade/multi/BUILD)：

```python
cc_library(
    name='hello_math',
    srcs=['src/math.cpp'],
    hdrs=['include/math.hpp'],
    export_incs=['include'],
)

cc_binary(
    name='hello',
    srcs=['src/main.cpp'],
    deps=[':hello_math'],
)
```

仍在 Blade 根目录执行：

```bash
blade build //multi:hello
blade run //multi:hello
```

程序输出 `answer = 42`。
`export_incs` 向使用者传递头文件目录，`deps` 表示当前目录的库目标。
`//multi:hello` 从工作区根定位目标，`:hello` 指向当前目录。

## 4. 依赖查询与编译数据库

```bash
blade query --deps //multi:hello
blade query --dependents //multi:hello_math
blade dump --compdb --to-file=compile_commands.json //multi:hello
```

`--deps` 查正向依赖，`--dependents` 查反向依赖。
支持 `dump --compdb` 的版本可以导出真实构建命令；先用 `blade dump --help` 确认接口。
再让 clangd 指向数据库目录。

公开上游 `cc_test` 默认接入配置的 GoogleTest。
本篇不为普通示例引入测试框架；接手测试目标时先读 `cc_test_config`，再确认测试入口和链接约定。

## 5. 常见错误与验证边界

| 现象 | 检查 |
|---|---|
| 找不到工作区 | 上层是否有 `BLADE_ROOT`，当前目录是否正确 |
| 不认识配置函数 | 当前版本是否支持该公开上游接口 |
| 头文件找不到 | 库是否导出包含目录，程序是否声明库依赖 |
| 找不到 Ninja 或 Python 版本过低 | 启动脚本实际选择的程序路径与版本 |

Blade 与 Bazel 的配置不互通，两个练习放在独立目录。
本轮构建、查询与导出结果见[逐篇审查记录](REVIEW.md)，书籍工程没有迁移为 Blade。

参考：[C/C++ 规则](https://github.com/blade-build/blade-build/blob/master/doc/en/build_rules/cc.md) · [配置](https://github.com/blade-build/blade-build/blob/master/doc/en/config.md) · [命令源码](https://github.com/blade-build/blade-build/blob/master/src/blade/command_line.py)。
