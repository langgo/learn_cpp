# 07 Bazel：从 MODULE.bazel 和 BUILD.bazel 开始

Bazel 使用 `BUILD.bazel` 声明目标，使用标签选择目标与依赖。
先构建一个文件，再引入包边界、库和测试。
示例固定 Bazel 7.4.1 与 rules_cc 0.1.1；其他版本应核对兼容性。

## 1. 最小完整工程

项目已提供[独立 Bazel 练习](../../examples/toolchain-basics/bazel)。
`hello.cpp` 使用 `<iostream>` 输出 `hello`，与编译器篇的单文件源码相同。

```text
bazel/
  hello.cpp
  MODULE.bazel
  BUILD.bazel
  .bazelrc
  .bazelversion
```

`MODULE.bazel` 声明模块和 C++ 规则依赖：

```starlark
module(name = "toolchain_basics", version = "0.1.0")
bazel_dep(name = "rules_cc", version = "0.1.1")
```

`BUILD.bazel` 的完整内容：

```starlark
load("@rules_cc//cc:defs.bzl", "cc_binary")

cc_binary(
    name = "hello",
    srcs = ["hello.cpp"],
)
```

`.bazelrc` 为 GCC/Clang 类工具链提供语言与警告选项：

```text
build --cxxopt=-std=c++23
build --cxxopt=-Wall
build --cxxopt=-Wextra
build --cxxopt=-Wpedantic
build:macos --macos_minimum_os=11.0
```

`.bazelversion` 内容为 `7.4.1`。Bazelisk 会据此选择版本；直接调用 Bazel 时仍应检查实际版本。
需要已安装的编译工具链，以及可访问的 registry 和外部仓库。

macOS 本例使用 SDK 支持的最低系统版本 11.0，构建和运行命令加 `--config=macos`。
以下构建命令按 macOS 使用该配置；Linux 去掉 `--config=macos`。
该选项避免 Bazel 旧默认部署目标低于当前 libc++ 的支持下限。
Linux 不需要这个命名配置；最低系统版本应按实际部署环境和 SDK 调整。

下面从仓库根目录进入 Bazel 练习，后续命令都在该工作区执行。

```bash
cd examples/toolchain-basics/bazel
bazel --version
bazel build //:hello --config=macos
bazel run //:hello --config=macos
```

预期程序输出：

```text
hello
```

## 2. 逐项读配置

| 写法 | 含义 |
|---|---|
| `module()` | 声明当前 Bzlmod 模块 |
| `bazel_dep()` | 声明依赖的 Bazel 模块与版本 |
| `load()` | 从规则文件载入构建规则 |
| `cc_binary()` | 声明 C++ 可执行目标 |
| `name` | 当前包中的目标名 |
| `srcs` | 显式输入源码 |
| `build --cxxopt=...` | .bazelrc 中的 C++ 编译选项 |

BUILD 文件使用 Starlark，不是任意 Python 脚本。
包含 BUILD 文件的目录称为包；Bzlmod 模块和这个“包”是不同概念。
旧工程可能使用 `WORKSPACE`，本篇采用 Bzlmod。

## 3. 多文件、库和测试

练习的 `multi/` 已包含源码和[完整 BUILD.bazel](../../examples/toolchain-basics/bazel/multi/BUILD.bazel)：

```starlark
load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_test")

cc_library(
    name = "hello_math",
    srcs = ["src/math.cpp"],
    hdrs = ["include/math.hpp"],
    strip_include_prefix = "include",
)

cc_binary(
    name = "hello",
    srcs = ["src/main.cpp"],
    deps = [":hello_math"],
)

cc_test(
    name = "hello_test",
    srcs = ["src/test_math.cpp"],
    deps = [":hello_math"],
)
```

仍在 `bazel/` 根目录执行：

```bash
bazel run //multi:hello --config=macos
bazel test //multi:hello_test --config=macos --test_output=errors
```

程序输出 `answer = 42`；测试通过时退出状态为 `0`。
`hdrs` 声明公开头文件，`strip_include_prefix` 让消费者写 `#include "math.hpp"`。
`deps` 声明目标依赖，并传递库的使用要求。

## 4. 读标签与查询

| 标签 | 含义 |
|---|---|
| `//:hello` | 根包的 `hello` |
| `//multi:hello` | `multi` 包的 `hello` |
| `:hello_math` | 当前包的库 |
| `//...` | 当前仓库的递归目标集合 |

```bash
bazel query 'deps(//multi:hello)'
bazel cquery //multi:hello --config=macos
bazel aquery //multi:hello --config=macos
bazel build //multi:hello --config=macos -s
```

`query` 看目标图，`cquery` 看配置后的目标，`aquery` 看实际构建动作。
`-s` 显示动作命令。这些命令不直接生成 clangd 编译数据库。

## 5. 常见错误与验证边界

| 现象 | 检查 |
|---|---|
| 找不到模块或下载失败 | registry、网络、证书和固定版本的兼容性 |
| 目标不可见 | 被依赖目标的 `visibility`；跨包访问需要明确声明 |
| 父包直接引用子包源码失败 | BUILD 文件形成包边界，不能按普通目录随意跨越 |
| 测试找不到资源 | 沙箱与运行文件布局；资源应通过规则声明 |

不要写死 `bazel-out` 内部路径。`bazel run` 负责选择正确的产物。
本例只处理普通头文件工程；本项目书籍的模块构建没有迁移到 Bazel。
本轮实际执行结果与外部下载限制见[逐篇审查记录](REVIEW.md)。

参考：[Bazel C++ 教程](https://bazel.build/start/cpp) · [标签](https://bazel.build/concepts/labels) · [查询](https://bazel.build/query/quickstart) · [rules_cc registry](https://registry.bazel.build/modules/rules_cc)。
