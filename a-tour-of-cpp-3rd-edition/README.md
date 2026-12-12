# A Tour of C++ 第三版学习笔记

这份笔记依据第三版完整 PDF，按原书章节翻译整理。
正文以 C++20 为背景，C++23 内容会单独标明版本和支持条件。
用简短说明、完整代码、实际输出和注释讲解知识点。

## 内容范围

| 内容 | 原书范围 |
|---|---|
| 正文 | 19 章，257 个编号小节 |
| 附录 A | Module std，5 个编号小节 |
| 全部编号小节 | 262 个，含父节、三级与四级编号 |
| Advice | 383 条 |
| 前后置材料 | 序言、致谢、完整书目与索引 |

来源：[A Tour of C++，第三版](<../book/A Tour of C++ - 3rd Edition (2022, C++20) - Bjarne Stroustrup.pdf>)。
作者为 Bjarne Stroustrup，2022 年出版，版权年份为 2023。
本地 PDF 共 312 页；正文的原书页码通常比 PDF 页码小 13。

## 阅读入口

- [序言与致谢](docs/00-preface.md)
- [全部小节与示例](CONTENTS.md)
- [附录 A：标准库模块](docs/20-module-std.md)
- [完整中文对照索引](docs/21-index.md)
- [原文编号与页码](source-map.json)

| 章 | 学习文档 | 原书页码 | 编号小节数 |
|---|---|---|---|
| 1 | [基础](docs/01-the-basics.md) | 1–20 | 16 |
| 2 | [用户自定义类型](docs/02-user-defined-types.md) | 21–28 | 6 |
| 3 | [模块化](docs/03-modularity.md) | 29–42 | 12 |
| 4 | [错误处理](docs/04-error-handling.md) | 43–52 | 9 |
| 5 | [类](docs/05-classes.md) | 53–70 | 13 |
| 6 | [基本操作](docs/06-essential-operations.md) | 71–86 | 18 |
| 7 | [模板](docs/07-templates.md) | 87–102 | 17 |
| 8 | [概念与泛型编程](docs/08-concepts-and-generic-programming.md) | 103–118 | 17 |
| 9 | [标准库概览](docs/09-library-overview.md) | 119–124 | 8 |
| 10 | [字符串与正则表达式](docs/10-strings-and-regular-expressions.md) | 125–136 | 9 |
| 11 | [输入输出与文件系统](docs/11-input-and-output.md) | 137–156 | 19 |
| 12 | [容器](docs/12-containers.md) | 157–172 | 11 |
| 13 | [算法](docs/13-algorithms.md) | 173–184 | 8 |
| 14 | [范围](docs/14-ranges.md) | 185–194 | 9 |
| 15 | [指针与值容器](docs/15-pointers-and-containers.md) | 195–212 | 14 |
| 16 | [工具组件](docs/16-utilities.md) | 213–226 | 19 |
| 17 | [数值计算](docs/17-numerics.md) | 227–236 | 11 |
| 18 | [并发](docs/18-concurrency.md) | 237–254 | 16 |
| 19 | [历史与兼容性](docs/19-history-and-compatibility.md) | 255–276 | 25 |

## 与第一版的关系

[第一版笔记](../a-tour-of-cpp-1st-edition/README.md)可用于对照基础知识和早期写法。
第三版按自身的原文、章节和小节独立整理。
模块、范围、概念、协程和新增标准库内容都有相应讲解。

| 处理内容 | 约定 |
|---|---|
| 原文知识点 | 保留定义、规则、条件、表格与建议 |
| 原书示例 | 补齐上下文，提供可运行程序与实际输出 |
| 版本变化 | 标明引入版本，区分 C++11 与 C++20 的规则 |
| 原书问题 | 核对原页后解释问题，示例使用正确写法 |
| 工具链条件 | 注明支持条件，区分原书入口、兼容构建与补充示例 |

## 文件组织

```text
README.md          阅读与构建入口
CONTENTS.md        全部编号小节与源码链接
source-map.json    原书页码、章节和小节清单
docs/              正文、附录、序言和完整索引
examples/          按章节与知识点命名的源码
CMakeLists.txt     全部示例的构建与运行
.agents/           按任务、类型组织的中间资料
```

提取文本、工具链探测和审查报告保存在 .agents 中。
正式文档直接引用学习资料和源码。

## 编译与运行

原书以 `import std;` 引入标准库，主要示例保留这个入口。
`std` 和 `std.compat` 是 C++23 标准库模块；模块语言机制自 C++20 引入。
需要宏时仍包含相应头文件，例如 `<cassert>`。
完整程序按 C++23 编译；各知识点的引入版本见正文。

请在本目录中执行以下命令。
默认构建使用已安装的官方 libc++ 标准库模块，开启严格警告并保留断言。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel 6
ctest --test-dir build --output-on-failure
./build/modules/bin/01_01_procedural_array_sum
```

Release 使用独立目录：

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --parallel 6
ctest --test-dir build-release --output-on-failure
```

| 示例类型 | 构建条件与位置 |
|---|---|
| 原书 `import std` 主程序 | 官方 libc++ 模块及匹配工具链；`build/modules/bin/文件名` |
| `std.compat` 程序 | 官方 `std.compat.cppm`，并依赖 `std` 模块 |
| 具名模块与头文件单元 | 匹配的 Clang 模块后端；`build/modules/bin/文件名` |
| 使用标准头文件的程序 | 按源码所需标准编译；`build/文件名` |

模块程序需要先编译接口，再编译导入它的程序。
CMake 已设置 BMI、对象文件和程序之间的构建依赖。
直接编译导入程序时，也需要指定匹配的 BMI 和链接对象。
具体步骤见[附录 A](docs/20-module-std.md)。

```bash
./build/modules/bin/20_01_import_std_without_macros
./build/modules/bin/03_02_02_named_module_interface_user
```

本机标准模块后端配置如下。参数可通过 CMake 调整。

| 项目 | 配置 |
|---|---|
| 标准模块编译器 | Homebrew LLVM 20.1.8 |
| 标准模块源文件 | LLVM 安装目录的官方 `std.cppm`、`std.compat.cppm` |
| 标准库实验接口 | `-fexperimental-library`；同时用于模块与程序 |
| macOS SDK | 26.5；部署目标 26.0 |
| 可调整参数 | `TOUR_STD_LLVM_ROOT`、`TOUR_STD_MACOS_SDK`、`TOUR_STD_MACOS_MIN` |
| 模块开关 | `TOUR_BUILD_STD_MODULES`、`TOUR_BUILD_MODULES` |

### 标准头文件兼容构建

尚未准备标准库模块的环境，可以显式启用头文件兼容构建。
CMake 在构建目录生成使用标准头文件的兼容副本，正式源码仍保留 `import std;`。
兼容副本与原程序执行相同的示例逻辑。

```bash
cmake -S . -B build-headers -DCMAKE_BUILD_TYPE=Debug \
  -DTOUR_HEADER_COMPATIBILITY=ON \
  -DTOUR_BUILD_MODULES=OFF -DTOUR_BUILD_STD_MODULES=OFF
cmake --build build-headers --parallel 6
ctest --test-dir build-headers --output-on-failure
./build-headers/01_01_procedural_array_sum
```

兼容模式需主动开启；工具链缺少模块或某个标准接口时，不会自动换成另一种实现。
关闭模块后，专门演示模块语义的程序不参与构建。
兼容构建所用编译器和标准库也需要支持各程序使用的接口。

## 标准库支持条件

标准接口的可用性取决于编译器、标准库版本及构建选项。
正文和源码分别标明引入版本、实现条件和实际执行的分支。
未执行的条件分支不能当作已经验证。

LLVM 20 的官方模块提供 `std::views::zip` 和 `std::ranges::to`。
某个特性测试宏未定义，不能据此断定对应接口不存在；需要核对实现或实际编译。
协程的语言机制与 `std::generator` 标准库类型也应分别判断。

以下状态对应上述 LLVM 20 官方模块后端的本轮探测与运行。
实验开关已用于构建；具体接口仍需分别核对。

| 接口 | 当前后端状态 |
|---|---|
| `std::views::zip`、`std::ranges::to` | 真实接口编译、运行通过 |
| `<spanstream>` 的 `std::ospanstream` | 接口探测未通过；保留条件代码与独立的固定缓冲补充示例 |
| `std::chrono::locate_zone`、`zoned_time` | 接口探测未通过；固定偏移示例单独说明 |
| `std::move_only_function` | 接口探测未通过；保留 C++23 条件代码 |
| `std::generator` | 标准库分支未执行；自建协程类型的原书补全示例实际运行 |
| 带执行策略的四种 scan | 策略重载分支未执行；无策略的标准 scan 实际运行 |
| 特殊数学函数 | `beta`、`riemann_zeta`、`sph_bessel` 探测未通过；保留真实接口 |

条件代码未执行时，程序输出会明确说明。
接口探测的结果适用于所列工具链与选项。

## 验证记录

验证日期：2026-12-04。
前后材料、原书编号和目录已按原文完整核对。

| 检查 | 结果 |
|---|---|
| 原书编号 | 262 个小节，顺序完整 |
| 原书建议 | 383 条 Advice，编号与顺序完整 |
| 前后置材料 | 序言、致谢、63 条书目、1,931 个索引词条 |
| 来源 | 本地 PDF 页数与 SHA-256 和来源映射一致 |
| 索引 | 全部英文、中文、页码、层级及章节链接已核对 |
| 目录 | 编号、小节标题、示例链接与章节锚点已核对 |
| 严格警告 | `-Wall -Wextra -Wpedantic -Wshadow -Werror` |
| 断言 | CMake 为所有构建配置保留断言 |
| Debug：官方标准库模块构建 | 273 个程序编译、运行全部通过 |
| Debug：显式头文件兼容构建 | 266 个程序编译、运行全部通过；关闭 7 个模块专用程序 |
| 源码一致性 | 本轮构建与运行前后，全部源码 SHA-256 一致 |
| Release | 本轮未运行 |

模块构建包含 264 个普通 `import std` 程序、3 个附录 `std`/`std.compat` 程序、4 个具名模块或头文件单元程序，以及 2 个使用原头文件入口的程序。
全部 262 个编号小节均有示例，另外保留 11 个补充程序。
程序的实际运行结果须对应当前源码、后端和编译配置。
未执行的标准接口不能算作已验证，具体支持条件见上表和对应小节。
