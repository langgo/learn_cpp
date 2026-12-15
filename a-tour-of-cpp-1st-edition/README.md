# A Tour of C++ 第一版学习笔记

这份笔记依据项目中的第一版 PDF（版权 2014）逐章整理。
用简短说明、完整代码、实际输出和表格讲解规则。
内容涵盖全部 14 章、143 个编号小节。

## 阅读入口

- [序言与致谢](docs/00-preface.md)
- [逐小节目录与示例](CONTENTS.md)
- [原书索引的中文对照](docs/15-index.md)
- [原文编号与页码映射](source-map.json)

| 章 | 中文学习文档 | 原书页码 | 编号小节数 |
|---|---|---|---|
| 1 | [基础](docs/01-the-basics.md) | 1–14 | 10 |
| 2 | [用户自定义类型](docs/02-user-defined-types.md) | 15–22 | 6 |
| 3 | [模块化](docs/03-modularity.md) | 23–32 | 8 |
| 4 | [类](docs/04-classes.md) | 33–58 | 19 |
| 5 | [模板](docs/05-templates.md) | 59–70 | 9 |
| 6 | [标准库概览](docs/06-library-overview.md) | 71–74 | 4 |
| 7 | [字符串与正则表达式](docs/07-strings-and-regular-expressions.md) | 75–84 | 8 |
| 8 | [I/O 流](docs/08-io-streams.md) | 85–94 | 9 |
| 9 | [容器](docs/09-containers.md) | 95–106 | 9 |
| 10 | [算法](docs/10-algorithms.md) | 107–116 | 8 |
| 11 | [工具组件](docs/11-utilities.md) | 117–132 | 16 |
| 12 | [数值计算](docs/12-numerics.md) | 133–140 | 8 |
| 13 | [并发](docs/13-concurrency.md) | 141–152 | 11 |
| 14 | [历史与兼容性](docs/14-history-and-compatibility.md) | 153–170 | 18 |

## 原书与当前标准

原书以 C++11 为背景，译文沿用这一语境。
涉及后续标准时，笔记会单独标明版本。
示例补齐了运行所需的上下文，也修正了已核实的问题。

| 内容 | 处理方式 |
|---|---|
| 原文解释、表格与建议 | 按原书章节整理，保留原意和全部内容 |
| 原书代码 | 保留教学意图，补齐头文件、main 和资源释放 |
| 后续标准功能 | 作为补充介绍，并标注 C++14/17/20/23 |
| 原书或排版问题 | 核对 PDF 原页后说明问题，并给出正确写法 |
| 序言、索引与参考文献 | 保留出处和原书页码，便于查阅原文 |

来源：[A Tour of C++，第一版](<../book/A Tour of C++ - 1st Edition (2013, C++11) - Bjarne Stroustrup.pdf>)。
作者 Bjarne Stroustrup；原书版权归其权利人。
中文笔记根据这份本地资料翻译整理，并补充运行示例。

## 运行示例

每个编号小节至少配有一个独立的 .cpp 示例。目录和文件名保留小节编号，并写明具体知识点。示例只使用标准库，统一按 C++23 验证。
CMake 在所有配置中保留示例的断言检查。以下命令适用于 macOS、Linux 的单配置生成器。请在本目录中执行。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
```

Release 使用独立构建目录：

```bash
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --parallel 4
ctest --test-dir build/release --output-on-failure
```

Visual Studio、Xcode 等多配置生成器需选择配置：

```bash
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

按小节运行或单独编译：

```bash
# 1.3 Hello, World!
./build/01_03_main_streams_and_function_calls

# 单独编译，不依赖 CMake
clang++ -std=c++23 -UNDEBUG -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/01_basics/01_03_main_streams_and_function_calls.cpp -o /tmp/tour-01-03
/tmp/tour-01-03
```

编译器和标准库都需要支持使用到的特性。
代码后附有实际输出；可能变化的值会单独说明。
查阅正文时，原书页码比 PDF 页码小 11。

单配置生成器的程序位于 `build/<程序名>`。
多配置生成器的程序通常位于 `build/Debug/` 等配置目录。

## 验证记录

验证日期：2026-12-04。
本轮按 C++23 实际编译并运行了全部 147 个程序，Debug 配置全部通过。
147 个程序包含 143 个编号小节的主示例和 4 个补充程序。
构建与运行前后的源码 SHA-256 一致，断言检查保留。
原书仍沿用 C++11 背景；本轮运行标准与原书版本分别说明。
Release 配置的命令见上文，本轮未运行 Release 验证。

## 内容组织

```text
README.md          阅读与运行入口
CONTENTS.md        143 个编号小节的文档与源码链接
source-map.json    从原 PDF 提取的完整小节与页码清单
docs/              14 章译文、序言与中文索引
examples/          按章节主题与知识点命名的完整源码
CMakeLists.txt     批量编译与运行示例
```

## 示例命名

| 内容 | 规则与示例 |
|---|---|
| 章节目录 | 编号 + 主题，如 01_basics、13_concurrency |
| 独立源码 | 小节编号 + 知识点，如 04_06_01_deep_copy_and_self_assignment.cpp |
| 标准补充 | 写明版本与主题，如 05_04_cpp20_concepts_and_range_references.cpp |
| 分离编译 | multi_translation_unit_vector，区分 interface、implementation、client |

源码路径、构建目标和运行命令沿用相同的知识点名称。
正文保留原书章节编号和标题，便于查阅与对照。
