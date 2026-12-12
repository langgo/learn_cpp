# 附录 A 标准库模块（Module std）

| 来源 | 范围 |
|---|---|
| 原书 | 《A Tour of C++》第 3 版，2022 年出版 |
| 书页 | 第 277—279 页；PDF 第 290—292 页 |
| 原背景 | C++20，以及当时计划中的部分 C++23 特性 |
| 编号 | 保留 A.1—A.5，以及全部 5 条建议 |
| 本章验证 | 严格按 C++23 验证；具名模块、头文件单元另按 C++20 验证 |

> 原书题辞译文：发明的一项关键，是让整套系统运转起来。
> —— J. Presper Eckert

附录介绍标准库模块尚未普及时可以采用的几种方式。
原书建议先检查实现的支持情况，再考虑头文件或自行封装模块。

本章使用的 `std` 模块由已安装的 libc++ 实现提供。
自定义模块使用自己的名称。
所有代码和输出都经过实际编译运行。

从 `a-tour-of-cpp-3rd-edition/` 执行下列准备命令。
构建产物留在被 Git 忽略的 `.agents/` 子目录。

```bash
tour_project=$PWD
tour_sources="$tour_project/examples/20_standard_library_modules"
tour_build="$tour_project/.agents/third-edition/build/manual-appendix"
mkdir -p "$tour_build"
cd "$tour_build"
tour_common=(-std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread)
tour_cxx=/opt/homebrew/opt/llvm@20/bin/clang++
tour_llvm=/opt/homebrew/opt/llvm@20
tour_sdk=/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk
tour_stdflags=("${tour_common[@]}" -isysroot "$tour_sdk" -mmacosx-version-min=26.0)
tour_includes=(-stdlib=libc++ -nostdinc++ -isystem "$tour_llvm/include/c++/v1")
tour_libraries=("-L$tour_llvm/lib/c++" "-Wl,-rpath,$tour_llvm/lib/c++")
tour_apple=(/usr/bin/clang++ "${tour_common[@]}" -fcxx-modules)
```

上述数组使用 bash/zsh 语法。
`-UNDEBUG` 在后续接口和源文件命令中启用断言。
将 BMI 编译为对象文件时，不再传入预处理选项，以避免无效参数警告。

## A.1 简介（Introduction）

来源：原书第 277 页；PDF 第 290 页。

2022 年写作时，`std` 模块尚未进入标准。
作者预期它会进入 C++23，并在各章使用 `import std;`。
现在标准库具名模块 `std`、`std.compat` 已属于 C++23。

语言的具名模块（named module）机制来自 C++20。
启用 C++20 并不保证标准库实现提供 `std` 模块。

`std` 的目标是通过一条导入语句获得标准库接口。
构建系统可复用预编译模块，而不必反复处理全部文本头文件。
本机标准库仍有未实现的接口，提供 `std` 模块不代表已完整支持 C++23。

原书仍列出头文件名称，因为这种传统方式普遍可用。
头文件组织带有历史因素，与库的概念划分并不完全对应。

| 导入方式 | 名称与宏 |
|---|---|
| `import std;` | 提供标准规定的 `std` 名称；不导出宏 |
| `import std.compat;` | 额外提供兼容旧代码所需的全局 C 名称 |
| `#include <cmath>` 等 | 可提供对应声明、宏和头文件规定的全局名称 |

例如，`std::sqrt` 可由 `std` 获得。
旧代码需要 `::sqrt` 等全局名称时，可考虑 `std.compat`。
它主要用于减少旧代码迁移时需要修改的名称。

具名模块不导出宏。
需要 `assert`、`EOF` 等宏时，使用对应头文件。

完整示例：[标准库导入](../examples/20_standard_library_modules/20_01_import_std_without_macros.cpp)。
最低标准：C++23；需要实现提供的 `std` 模块。

```cpp
// 对应《A Tour of C++》第 3 版 §A.1；原书第 277 页，PDF 第 290 页。
// 教学重点：真实标准库具名模块提供 std 名称，不导出预处理宏。

import std;

// EOF 是 <cstdio> 的宏；单独导入 std 不应使它可见。
#ifdef EOF
#error import std must not export the EOF macro
#endif

int main()
{
    std::vector<int> values{3, 1, 2};
    // 同一次导入提供容器、ranges 算法和格式化函数的声明。
    std::ranges::sort(values);
    if (values != std::vector<int>{1, 2, 3}) {
        return 1;
    }
    std::cout << std::format("sorted: {} {} {}\n", values[0], values[1], values[2]);
    std::cout << "EOF exported: false\n";
}
```

实际输出：

```text
sorted: 1 2 3
EOF exported: false
```

本机使用 Homebrew LLVM 20.1.8 的官方模块源。
先生成 BMI（built module interface），再编译为对象文件。
使用模块的程序同时需要 BMI 和对应的对象文件。

```bash
"$tour_cxx" "${tour_stdflags[@]}" "${tour_includes[@]}" -UNDEBUG \
  -Wno-reserved-module-identifier \
  --precompile "$tour_llvm/share/libc++/v1/std.cppm" -o std.pcm
"$tour_cxx" "${tour_stdflags[@]}" -c std.pcm -o std.o
"$tour_cxx" "${tour_stdflags[@]}" "${tour_includes[@]}" -UNDEBUG \
  -fmodule-file=std=std.pcm \
  "$tour_sources/20_01_import_std_without_macros.cpp" std.o \
  "${tour_libraries[@]}" -o 20_01_import_std_without_macros
./20_01_import_std_without_macros
```

`-Wno-reserved-module-identifier` 仅用于标准库实现的模块接口。
`-L` 和运行时搜索路径都指向同一份 libc++。
这里没有自建或替换标准模块。

头文件与具名模块能够共存。
同一组声明经两种方式引入后，仍应保持一致。
这一性质支持大型代码库逐步迁移。

补充示例：[头文件与模块共存](../examples/20_standard_library_modules/20_01_headers_and_named_module.cpp)。
最低标准：C++23；使用上一段生成的 `std.pcm`、`std.o`。

```cpp
// 对应《A Tour of C++》第 3 版 §A.1；原书第 277 页，PDF 第 290 页。
// 教学重点：头文件与标准库具名模块能在同一程序中使用。

#include <cassert>
#include <vector>

import std;

int main()
{
    // 两种方式引入同一组库声明；vector 仍是同一个标准库类型。
    const std::vector<int> values{1, 2, 3};
    assert(values.size() == 3);
    // assert 宏来自 <cassert>，不是由 import std 导出。
    std::cout << "header + std module: true\n";
}
```

```text
header + std module: true
```

```bash
"$tour_cxx" "${tour_stdflags[@]}" "${tour_includes[@]}" -UNDEBUG \
  -fmodule-file=std=std.pcm \
  "$tour_sources/20_01_headers_and_named_module.cpp" std.o \
  "${tour_libraries[@]}" -o 20_01_headers_and_named_module
./20_01_headers_and_named_module
```

## A.2 使用实现提供的模块（Use What Your Implementation Offers）

来源：原书第 278 页；PDF 第 291 页。

**原书 2022 年实验方案（第 278 页）：**依赖当时 Visual Studio 的实验组件。

```cpp
// 历史片段：依赖旧实验模块；当前应用不能自行声明保留的 std 模块名。
export module std;
export import std.regex;
export import std.filesystem;
export import std.memory;
export import std.threading;
export import std.core;
```

这是出版时的过渡建议，不是 C++23 标准库模块的组织方式。
这里不创建假的 std 模块，实际程序使用实现提供的 std / std.compat。

若实现已有 `std` 或等价模块，优先使用它。
实现可能将模块标为实验功能，并要求特定选项或预编译步骤。
因此，应先检查编译器和标准库的支持情况，不能只看语言版本。

| 本机配置 | 实际条件 |
|---|---|
| Apple Clang 21 默认 | 不识别本章的模块语法 |
| Apple Clang 21 加 `-fcxx-modules` | 支持具名模块；CLT 未提供 `std.cppm` |
| Homebrew LLVM 20.1.8 | 提供官方 `std.cppm`、`std.compat.cppm` |
| LLVM20 加 SDK26.5 | 严格 C++23 模式的标准模块已验证 |

默认 SDK27 与 LLVM20 的数学宏处理存在兼容问题。
这一问题使标准模块在预编译时报错：`INFINITY`、`NAN` 未声明。
这里改用已安装的 SDK26.5，仍按严格 C++23 模式编译。

BMI 对编译环境敏感。
改变编译器、标准模式、SDK、目标或库配置后，应重新生成。
头文件模块的缓存也不能当作标准库具名模块的 BMI 使用。

原书介绍了 2022 年春季的 Visual Studio 实验方案。
它通过 `export import` 聚合下列模块。
原书在这些再导出语句之前写了 `export module std;`。

| 当时的实验模块 | 原书对应头文件 |
|---|---|
| `std.regex` | `<regex>` |
| `std.filesystem` | `<filesystem>` |
| `std.memory` | `<memory>` |
| `std.threading` | `<atomic>`、`<condition_variable>`、`<future>`、`<mutex>`、`<shared_mutex>`、`<thread>` |
| `std.core` | 其余标准库组件 |

当时需要 C++20 编译器及启用实验模块的选项。
实验接口会随实现演进而变化。
这份历史清单不等于当前 C++23 的标准模块划分。

完整示例：[兼容模块](../examples/20_standard_library_modules/20_02_std_compat_global_c_names.cpp)。
最低标准：C++23；使用实现提供的 `std.compat`。

```cpp
// 对应《A Tour of C++》第 3 版 §A.2；原书第 278 页，PDF 第 291 页。
// 教学重点：使用实现提供的 std.compat，同时获得 std 和全局 C 名称。

import std.compat;

// std.compat 是具名模块，也不导出 C 头文件中的宏。
#ifdef EOF
#error import std.compat must not export the EOF macro
#endif

int main()
{
    // ::printf 来自兼容模块；负返回值表示输出失败。
    const int written = ::printf("global printf: %d\n", 42);
    if (written < 0) {
        return 1;
    }
    std::vector<int> values{1, 2, 3};
    // std.compat 再导出 std；无需再写 import std。
    std::cout << "std vector size: " << values.size() << '\n';
    // 全局数学函数名也可用于迁移旧代码；不对浮点精确相等作断言。
    std::cout << "global sqrt: " << ::sqrt(81.0) << '\n';
    std::cout << "EOF exported: false\n";
}
```

实际输出：

```text
global printf: 42
std vector size: 3
global sqrt: 9
EOF exported: false
```

`std.compat` 再导出 `std`，因此同一程序可以同时使用这两种名称。
本例未包含 `<cstdio>`，仍能调用 `::printf`。
宏 `EOF` 仍不可见。

先执行 A.1 的 `std` 构建，再生成兼容模块。

```bash
"$tour_cxx" "${tour_stdflags[@]}" "${tour_includes[@]}" -UNDEBUG \
  -Wno-reserved-module-identifier -fmodule-file=std=std.pcm \
  --precompile "$tour_llvm/share/libc++/v1/std.compat.cppm" -o std.compat.pcm
"$tour_cxx" "${tour_stdflags[@]}" -fmodule-file=std=std.pcm \
  -c std.compat.pcm -o std.compat.o
"$tour_cxx" "${tour_stdflags[@]}" "${tour_includes[@]}" -UNDEBUG \
  -fmodule-file=std=std.pcm -fmodule-file=std.compat=std.compat.pcm \
  "$tour_sources/20_02_std_compat_global_c_names.cpp" std.o std.compat.o \
  "${tour_libraries[@]}" -o 20_02_std_compat_global_c_names
./20_02_std_compat_global_c_names
```

## A.3 使用头文件（Use Headers）

来源：原书第 278 页；PDF 第 291 页。

实现不支持模块，或尚未提供 `std` 时，可以使用标准头文件。
头文件普遍可用，但需要明确每项声明来自哪里。

可从[第 9 章](09-library-overview.md)或 [cppreference](https://en.cppreference.com/w/cpp/header) 查询。
不要依赖其他头文件偶然间接包含所需声明。

原书列出的常用头文件如下。

| 头文件 | 常见声明 |
|---|---|
| `<iostream>` | 标准输入输出流 |
| `<string>` | `std::string` |
| `<vector>` | `std::vector` |
| `<list>` | `std::list` |
| `<memory>` | 智能指针与内存工具 |
| `<algorithm>` | 排序等算法 |

原书三处将 `<algorithm>` 写成 `<algorithms>`。
这已由[作者勘误](https://stroustrup.com/tour3_errata.html)确认，并非新头文件名称。

完整示例：[显式标准头文件](../examples/20_standard_library_modules/20_03_explicit_standard_headers.cpp)。
最低标准：C++14，因使用 `std::make_unique`。
无需模块选项；使用 Apple Clang 的系统标准库。

```cpp
// 对应《A Tour of C++》第 3 版 §A.3；原书第 278 页，PDF 第 291 页。
// 教学重点：按实际使用的声明选择标准头文件，缺少模块时仍可运行。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <list>
#include <memory>
#include <string>
#include <vector>

int main()
{
    const std::string label{"headers"};
    std::vector<int> values{3, 1, 2};
    std::sort(values.begin(), values.end());
    // 每项声明来自对应头文件；<vector> 不保证间接提供算法声明。
    const std::list<int> copied(values.begin(), values.end());
    const auto owned = std::make_unique<int>(copied.front());
    assert((values == std::vector<int>{1, 2, 3}));
    assert(copied.size() == 3 && *owned == 1);
    std::cout << label << ": " << values[0] << ' ' << values[1] << ' ' << values[2] << '\n';
    std::cout << "copied list size: " << copied.size() << '\n';
    std::cout << "owned value: " << *owned << '\n';
}
```

实际输出：

```text
headers: 1 2 3
copied list size: 3
owned value: 1
```

```bash
/usr/bin/clang++ "${tour_common[@]}" -UNDEBUG \
  "$tour_sources/20_03_explicit_standard_headers.cpp" \
  -o 20_03_explicit_standard_headers
./20_03_explicit_standard_headers
```

逐项选择头文件较繁琐时，也可建立聚合头文件 `std.h`。
下列片段可直接保存为头文件。
它通过文本包含引入声明，并非标准库模块。

```cpp
// std.h：可选聚合头；按实际项目裁剪内容。
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <algorithm>
```

随后在源文件中写 `#include "std.h"`。
重复包含大量头文件可能使编译变慢。
原书因此仍推荐可用的模块方案。

## A.4 自建模块的历史方案（Make Your Own module std）

来源：原书第 278—279 页；PDF 第 291—292 页。

**原书自建片段（第 279 页）：**保留作者的路径与声明，以便理解后面的必要更正。

```cpp
// 编译错误：<algorithms> 不存在，export istream 等也不是完整导出声明。
module;
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <algorithms>
export module std;
export istream;
export ostream;
export iostream;
```

```cpp
// 历史片段：依赖预编译的头文件单元；algorithms 拼写错误，std 名称现已保留。
export module std;
export import "iostream";
export import "string";
export import "vector";
export import "list";
export import "memory";
export import "algorithms";
```

原书单独的 `import "iostream";` 表示直接导入头文件单元。
能否找到这种引号路径由实现的搜索与头单元映射决定，不把它当作已构建的具名模块。
下方 tour_facilities 与实际项目头单元是编译可验证的对照，未伪装成标准 std。

原书将自行包装标准库列为最后一种选择。
它通常需要更多工作，但完成后可以共享。

原方案先包含 A.3 表中的头文件，再选择需要导出的声明。
全局模块片段位于 `module;` 与具名模块声明之间。
这样，文本头文件中的声明就不会附着到应用的具名模块。

原文的模块名 `std` 属于 2022 年的历史建议。
当前应用程序不能声明 `std`、`std2022` 等保留模块名。
模块名的首段若为 `std` 后接零个或多个数字，就受这一规则限制。

该限制不要求编译器必须诊断。
本机编译器会给出保留模块名警告。
需要区分实现提供的标准模块和应用自行声明的模块。

原书的 `export istream;` 等行不是完整合法的导出声明。
以下错误已在完整模块上下文中编译确认。

```cpp
// 编译错误：导出语句缺少完整的声明形式。
module;
#include <iostream>
export module invalid_exports;
export istream;
export ostream;
export iostream;
```

实际诊断包含 `a type specifier is required for all declarations`。
可以改写为完整的导出声明、导出的 `using` 声明或自行定义的包装接口。
修正头文件拼写并不能修复这些导出语句的语法错误。

完整示例由两个文件组成。
最低标准：C++20；模块名采用 `tour_facilities`。

接口文件：[导出选定声明](../examples/20_standard_library_modules/tour_facilities.cppm)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.4；原书第 278—279 页，PDF 第 291—292 页。
// 教学重点：从全局模块片段的头文件中，选择要导出的 using 声明。

module;
#include <algorithm>
#include <array>
#include <iostream>

// 应用模块使用自己的名称；std、std2022 等名称被保留。
export module tour_facilities;

export namespace tour {
    using std::array;
    using std::sort;
    using std::cout;
    // 输出字符和字符串还需要非成员重载，不能只导出 cout 对象。
    using std::operator<<;
}
```

主程序：[使用自定义模块](../examples/20_standard_library_modules/20_04_named_library_exports.cpp)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.4；原书第 278—279 页，PDF 第 291—292 页。
// 教学重点：使用自己命名的库模块，并处理导出声明的查找边界。

import tour_facilities;

// using 声明位于 tour 中；引入该重载供表达式的正常查找使用。
using tour::operator<<;

int main()
{
    tour::array<int, 3> values{3, 1, 2};
    // 用原生指针作为迭代器，避免额外导出内部迭代器的关联运算符。
    tour::sort(values.data(), values.data() + values.size());
    if (values[0] != 1 || values[1] != 2 || values[2] != 3) {
        return 1;
    }
    tour::cout << "custom module: " << values[0] << ' ' << values[1] << ' ' << values[2] << '\n';
}
```

实际输出：

```text
custom module: 1 2 3
```

模块名不会自动创建同名命名空间。
本例显式导出 `tour` 中的 `using` 声明。
字符输出所需的非成员重载则通过正常名称查找引入。

仅导出容器别名，并不意味着导出了它的全部关联操作。
本例通过数组的原生指针进行迭代，避免遗漏内部迭代器的运算符。
它演示封装方法，不是完整的标准库模块实现。

```bash
"${tour_apple[@]}" -UNDEBUG --precompile "$tour_sources/tour_facilities.cppm" \
  -o tour_facilities.pcm
"${tour_apple[@]}" -c tour_facilities.pcm -o tour_facilities.o
"${tour_apple[@]}" -UNDEBUG -fmodule-file=tour_facilities=tour_facilities.pcm \
  "$tour_sources/20_04_named_library_exports.cpp" tour_facilities.o \
  -o 20_04_named_library_exports
./20_04_named_library_exports
```

原书还提出再导出头文件单元（header unit）的捷径。
这一方案对 A.3 的六个头文件分别使用 `export import`。
这种方法仍需为每个头文件建立可导入的预编译单元。

原书使用 `import "iostream";` 这样的头文件单元导入。
本例使用项目中的实际头文件，明确其搜索路径和 BMI。

直接导入头文件单元会引入其中的宏。
它还可能提供头文件规定的全局名称。
因此，头文件单元与具名模块遵循不同的导入规则。

下例完整演示该捷径，不使用保留模块名。
最低标准：C++20；本机头文件单元支持处于实验阶段。

头文件：[头文件单元的声明与宏](../examples/20_standard_library_modules/header_values.hpp)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
// 教学重点：头文件单元中的声明与宏，在再导出时有不同规则。

#ifndef TOUR_HEADER_VALUES_HPP
#define TOUR_HEADER_VALUES_HPP

#define TOUR_HEADER_UNIT_NUMBER 7

namespace tour {
    inline int header_value()
    {
        return TOUR_HEADER_UNIT_NUMBER;
    }
}

#endif
```

接口：[再导出头文件单元](../examples/20_standard_library_modules/tour_header.cppm)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
// 教学重点：再导出已预编译的头文件单元，避免重写其全部接口。

export module tour_header;

// 再导出声明，但具名模块不会把头文件中的宏交给使用者。
export import "header_values.hpp";
```

主程序：[检查再导出的宏边界](../examples/20_standard_library_modules/20_04_header_unit_reexport.cpp)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
// 教学重点：具名模块再导出头文件单元时，保留声明而不导出宏。

#include <cassert>
#include <iostream>

import tour_header;

#ifdef TOUR_HEADER_UNIT_NUMBER
#error a named module must not export a header unit macro
#endif

int main()
{
    const int value = tour::header_value();
    assert(value == 7);
    std::cout << "reexported value: " << value << '\n';
    std::cout << "reexported macro: false\n";
}
```

实际输出：

```text
reexported value: 7
reexported macro: false
```

先将头文件预编译为 BMI，再由 `tour_header` 再导出其中的声明。
使用者可以调用函数，但看不见该头文件中的宏。

```bash
"${tour_apple[@]}" -UNDEBUG -Wno-experimental-header-units \
  -fmodule-header=user "$tour_sources/header_values.hpp" -o header_values.pcm
"${tour_apple[@]}" -UNDEBUG -Wno-experimental-header-units \
  -I "$tour_sources" -fmodule-file=header_values.pcm \
  --precompile "$tour_sources/tour_header.cppm" -o tour_header.pcm
"${tour_apple[@]}" -Wno-experimental-header-units -fmodule-file=header_values.pcm \
  -c tour_header.pcm -o tour_header.o
"${tour_apple[@]}" -UNDEBUG -Wno-experimental-header-units \
  -fmodule-file=tour_header=tour_header.pcm \
  "$tour_sources/20_04_header_unit_reexport.cpp" tour_header.o \
  -o 20_04_header_unit_reexport
./20_04_header_unit_reexport
```

`-Wno-experimental-header-units` 仅关闭实现状态提示。
普通源码的警告仍按错误处理。

原书认为，头文件单元通常比重复文本包含更快，
而精心组织的具名模块还可以进一步提高速度。
实际速度取决于实现、缓存和构建流程；本章没有计时。

## A.5 建议（Advice）

来源：原书第 279 页；PDF 第 292 页。

保留原书五条建议的顺序，并标明当前规则修正。

| 编号 | 建议及条件 | 原书位置 |
|---|---|---|
| 1 | 优先使用实现提供的模块。 | §A.2 |
| 2 | 使用模块；实现不支持时，可按 A.3 使用头文件。 | §A.3 |
| 3 | 优先使用具名模块，而不是头文件单元。 | §A.4 |
| 4 | 全局 C 名称可通过 `std.compat` 获得；所需宏用对应 `#include` 引入。 | §A.1 |
| 5 | 避免宏。 | §A.1；CG ES.30、ES.31 |

原书第 4 条同时提到宏和全局 C 名称。
其中有关宏的部分与 A.1 的规则冲突，不能直接照用。
`std.compat` 也是具名模块，不导出宏。

本节对照 A.4，直接导入一个头文件单元。
宏仅用于验证这一行为；普通常量优先使用 `constexpr`。

头文件：[宏与类型化常量](../examples/20_standard_library_modules/advice_values.hpp)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.5；原书第 279 页，PDF 第 292 页。
// 教学重点：直接导入头文件单元，仍能看见其中的预处理宏。

#ifndef TOUR_ADVICE_VALUES_HPP
#define TOUR_ADVICE_VALUES_HPP

// 此宏只为演示头文件单元的行为；普通常量优先用 constexpr。
#define TOUR_HEADER_UNIT_VALUE 42

inline constexpr int kAdviceValue = TOUR_HEADER_UNIT_VALUE;

#endif
```

完整示例：[直接导入的宏可见性](../examples/20_standard_library_modules/20_05_header_unit_macro_visibility.cpp)。
最低标准：C++20；需要编译器的头文件单元支持。

```cpp
// 对应《A Tour of C++》第 3 版 §A.5；原书第 279 页，PDF 第 292 页。
// 教学重点：直接导入头文件单元会引入宏，因此优先使用具名模块。

#include <cassert>
#include <iostream>

import "advice_values.hpp";

#ifndef TOUR_HEADER_UNIT_VALUE
#error a directly imported header unit must expose this macro
#endif

int main()
{
    // 宏在预处理时替换；constexpr 常量则遵循正常的类型与作用域规则。
    const int macro_value = TOUR_HEADER_UNIT_VALUE;
    assert(macro_value == kAdviceValue && kAdviceValue == 42);
    std::cout << "direct header-unit macro: " << macro_value << '\n';
    std::cout << "constexpr value: " << kAdviceValue << '\n';
}
```

实际输出：

```text
direct header-unit macro: 42
constexpr value: 42
```

```bash
"${tour_apple[@]}" -UNDEBUG -Wno-experimental-header-units \
  -fmodule-header=user "$tour_sources/advice_values.hpp" -o advice_values.pcm
"${tour_apple[@]}" -UNDEBUG -Wno-experimental-header-units \
  -I "$tour_sources" -fmodule-file=advice_values.pcm \
  "$tour_sources/20_05_header_unit_macro_visibility.cpp" \
  -o 20_05_header_unit_macro_visibility
./20_05_header_unit_macro_visibility
```

直接导入时，宏参与预处理替换。
`constexpr` 常量则遵守类型、作用域和表达式规则。
两者的数值相同，但采用的语言机制不同。

本章已编译运行 5 个主例和 2 个补充程序。
验证还覆盖了声明与输出的一致性、头文件与模块共存，以及两种宏可见性边界。
不以这些结果推断全部编译器或全部 C++23 接口的支持程度。

原书引用：[Minimal module support for the standard library，P2412R0](https://wg21.link/P2412R0)。
相关规则：[Clang 标准 C++ 模块文档](https://clang.llvm.org/docs/StandardCPlusPlusModules.html)。
宏建议：[C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Res-macros)。
