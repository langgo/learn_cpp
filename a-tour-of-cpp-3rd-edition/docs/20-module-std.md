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

这一章说明怎样把标准库引入程序。原书写作时，标准库模块还不普遍，所以同时介绍了几种做法。
使用时先看编译器和标准库已经提供什么，再决定用模块、头文件，还是自己写一个模块。

这里使用已安装的 libc++ 提供的 `std` 模块。自己写的模块使用另外的名称。
下面的可运行示例都已编译运行；历史片段和错误片段会单独标注。

先进入 `a-tour-of-cpp-3rd-edition/`，再执行下面的准备命令。
生成的文件放在 `.agents/` 子目录中，这个目录不会提交到 Git。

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

上面的命令数组使用 bash/zsh 语法。
后续编译源码和模块接口时，`-UNDEBUG` 保证断言开启。
BMI 是保存模块声明的预编译文件，已经处理过头文件和宏。把它编译为对象文件时，不再传预处理选项，否则编译器会提示这些选项无效。

## A.1 简介（Introduction）

来源：原书第 277 页；PDF 第 290 页。

作者在 2022 年写书时，`std` 模块还没有加入标准。他预计它会加入 C++23，所以书中已经使用 `import std;`。
现在，`std` 和 `std.compat` 已是 C++23 规定的标准库模块。

C++20 加入的是有名称的模块语法，也叫具名模块（named module）。
编译器支持这套语法，并不表示标准库已经提供 `std` 模块。这两项需要分开检查。

有了 `std` 模块，一句导入就能使用它提供的标准库名称。模块可以预先编译，其他源码使用时不必反复处理整套头文件。
但提供 `std` 模块，不等于已经实现全部 C++23 功能；本机标准库仍有缺少的接口。

原书仍列出头文件名称，因为大多数工具都支持这种写法。
头文件怎样分组还受历史影响，所以一个概念不一定正好对应一个头文件。

| 导入方式 | 名称与宏 |
|---|---|
| `import std;` | 可以使用标准规定的 `std` 名称，但不会引入宏 |
| `import std.compat;` | 也能使用 `std` 名称，还能使用旧代码中的全局 C 名称 |
| `#include <cmath>` 等 | 可提供对应声明、宏和头文件规定的全局名称 |

例如，导入 `std` 后可以写 `std::sqrt`。
如果旧代码写的是 `::sqrt`，可以导入 `std.compat`，减少需要改名的地方。开头的 `::` 表示从全局命名空间查找。

具名模块不会把宏提供给导入者。使用 `assert`、`EOF` 等宏时，仍要包含它们规定的头文件。

完整示例：[标准库导入](../examples/20_standard_library_modules/20_01_import_std_without_macros.cpp)。
最低标准：C++23；需要实现提供的 `std` 模块。

```cpp
// 对应《A Tour of C++》第 3 版 §A.1；原书第 277 页，PDF 第 290 页。
// 本例：导入标准库提供的 std 模块，可以使用 std 名称，但不能使用其中的宏。

// 导入一次 std，就能使用容器、ranges 算法和格式化函数。
import std;

// EOF 是 <cstdio> 中的宏；只导入 std 时，这个宏应当不可见。
#ifdef EOF
#error import std must not export the EOF macro
#endif

int main()
{
    std::vector<int> values{3, 1, 2};

    // 把整个 vector 交给 ranges::sort，排序会直接修改其中的元素。
    std::ranges::sort(values);

    // 排序结果不对就返回 1，用返回码检查结果，不需要 assert 宏。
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

本机使用 Homebrew LLVM 20.1.8 安装的官方模块源码。
先把模块接口编译成 BMI（built module interface），让编译器能读取模块中的声明；再把 BMI 编译成对象文件，供链接使用。
编译下面这个程序时，要指定 BMI，并带上对应的对象文件。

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

`-Wno-reserved-module-identifier` 只用于编译标准库提供的模块接口。
`-L` 指定链接时的库目录；运行时搜索路径也指向同一份 libc++。这保证编译、链接和运行使用匹配的库。

同一个程序可以同时包含头文件和导入模块。两种方式引入的同一个库类型仍应一致。
因此，大项目可以逐步改用模块，不必一次改完全部源码。

补充示例：[头文件与模块共存](../examples/20_standard_library_modules/20_01_headers_and_named_module.cpp)。
最低标准：C++23；使用上一段生成的 `std.pcm`、`std.o`。

```cpp
// 对应《A Tour of C++》第 3 版 §A.1；原书第 277 页，PDF 第 290 页。
// 本例：在同一程序中同时包含头文件和导入 std 模块。

// assert 由 <cassert> 提供；只导入模块还不能使用这个宏。
#include <cassert>
#include <vector>

// 先包含头文件，再导入模块，使用的仍是同一个 std::vector 类型。
import std;

int main()
{
    const std::vector<int> values{1, 2, 3};

    assert(values.size() == 3);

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
// 历史片段：依赖当时的实验模块；今天的应用不能自己定义 std 模块。
export module std;
export import std.regex;
export import std.filesystem;
export import std.memory;
export import std.threading;
export import std.core;
```

这是作者在出版时给出的过渡做法。今天的 C++23 标准库模块并不是按这组实验模块划分的。
本章实际运行的程序使用标准库提供的 `std` / `std.compat`。

如果标准库已经提供 `std` 或同类模块，优先直接使用。
有些工具把模块支持列为实验功能，需要加选项或提前编译接口。因此，要查清具体工具的使用方法，不能只加一个 C++20 或 C++23 选项就认为它能用。

| 本机配置 | 实际条件 |
|---|---|
| Apple Clang 21 默认 | 不识别本章的模块语法 |
| Apple Clang 21 加 `-fcxx-modules` | 支持具名模块；CLT 未提供 `std.cppm` |
| Homebrew LLVM 20.1.8 | 提供官方 `std.cppm`、`std.compat.cppm` |
| LLVM20 加 SDK26.5 | 严格 C++23 模式的标准模块已验证 |

本机默认 SDK27 与 LLVM20 处理数学宏时不匹配，预编译标准模块会报告 `INFINITY`、`NAN` 未声明。
这里改用已安装的 SDK26.5，并继续按严格 C++23 模式编译。

BMI 要与生成它的编译环境匹配。换了编译器、标准版本、SDK、目标平台或库配置，就应重新生成。
头文件模块的缓存也不能直接当作 `std` 具名模块的 BMI。

原书介绍的 Visual Studio 实验方案来自 2022 年春季。它先写 `export module std;`，再用 `export import` 把下列模块提供的声明集中提供给使用者。
这种“导入后再提供给自己的导入者”的做法，称为再导出。

| 当时的实验模块 | 原书对应头文件 |
|---|---|
| `std.regex` | `<regex>` |
| `std.filesystem` | `<filesystem>` |
| `std.memory` | `<memory>` |
| `std.threading` | `<atomic>`、`<condition_variable>`、`<future>`、`<mutex>`、`<shared_mutex>`、`<thread>` |
| `std.core` | 其余标准库组件 |

当时要使用 C++20 编译器，并开启实验模块选项。实验接口可能随工具版本改变。
这张表记录的是当时的做法，不能当作今天 C++23 的标准模块清单。

完整示例：[兼容模块](../examples/20_standard_library_modules/20_02_std_compat_global_c_names.cpp)。
最低标准：C++23；使用实现提供的 `std.compat`。

```cpp
// 对应《A Tour of C++》第 3 版 §A.2；原书第 278 页，PDF 第 291 页。
// 本例：导入 std.compat，同时使用 std 中的名称和全局 C 名称。

// 导入 std.compat 也能使用 std 中的名称，还能使用旧代码中的全局 C 名称。
import std.compat;

// std.compat 也是具名模块，不会提供 C 头文件中的宏。
#ifdef EOF
#error import std.compat must not export the EOF macro
#endif

int main()
{
    // std.compat 提供 ::printf；返回负数时，说明输出失败。
    // 开头的 :: 表示在全局命名空间查找这个函数。
    const int written = ::printf("global printf: %d\n", 42);
    if (written < 0) {
        return 1;
    }

    std::vector<int> values{1, 2, 3};

    std::cout << "std vector size: " << values.size() << '\n';

    // 旧代码也可以继续使用全局数学函数名；这里不要求浮点结果精确相等。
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

导入 `std.compat` 也能使用 `std` 中的名称，还能使用兼容的全局 C 名称。
所以本例不包含 `<cstdio>` 也能调用 `::printf`，但仍不能使用其中的宏 `EOF`。

先按 A.1 编译 `std` 模块，再编译依赖它的 `std.compat` 模块。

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

工具不支持模块，或标准库还没有提供 `std` 时，可以继续包含标准头文件。
这种写法普遍可用，只要查清每个功能需要哪个头文件。

可从[第 9 章](09-library-overview.md)或 [cppreference](https://en.cppreference.com/w/cpp/header) 查询。
不要因为包含一个头文件后碰巧能用另一个功能，就省掉那个功能规定的头文件。换一套标准库后，这种写法可能无法编译。

原书列出的常用头文件如下。

| 头文件 | 常见声明 |
|---|---|
| `<iostream>` | 标准输入输出流 |
| `<string>` | `std::string` |
| `<vector>` | `std::vector` |
| `<list>` | `std::list` |
| `<memory>` | 智能指针与内存工具 |
| `<algorithm>` | 排序等算法 |

原书有三处把 `<algorithm>` 写成 `<algorithms>`。[作者勘误](https://stroustrup.com/tour3_errata.html)已确认这是拼写错误，正确名称没有末尾的 s。

完整示例：[显式标准头文件](../examples/20_standard_library_modules/20_03_explicit_standard_headers.cpp)。
最低标准：C++14，因使用 `std::make_unique`。
无需模块选项；使用 Apple Clang 的系统标准库。

```cpp
// 对应《A Tour of C++》第 3 版 §A.3；原书第 278 页，PDF 第 291 页。
// 本例：按用到的功能包含头文件；工具不支持模块时也能编译运行。

// 用到什么功能，就包含它规定的头文件；不能靠 <vector> 顺带提供算法声明。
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

    const std::list<int> copied(values.begin(), values.end());

    // 新整数是 list 中值的副本，有独立存储，不依赖 list 元素的地址。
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

如果经常用同一组头文件，也可以把它们集中写在一个 `std.h` 中。下面这段代码可以保存成这个头文件。
然后包含 `std.h`，就会一并包含其中列出的头文件；它仍是文本包含，不是标准库模块。

```cpp
// std.h：把常用头文件集中写在这里，可以按项目需要删减。
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <algorithm>
```

使用时，在源码中写 `#include "std.h"`。
每份源码重复处理大量头文件可能让编译变慢，因此原书更推荐已经可用的模块方案。

## A.4 自建模块的历史方案（Make Your Own module std）

来源：原书第 278—279 页；PDF 第 291—292 页。

**原书自建片段（第 279 页）：**保留作者的路径与声明，以便理解后面的必要更正。

```cpp
// 编译错误：头文件名称 algorithms 拼错了，export istream 等也没有写出完整声明。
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
// 历史片段：使用前要编译头文件单元；algorithms 拼错了，今天也不能自己定义 std 模块。
export module std;
export import "iostream";
export import "string";
export import "vector";
export import "list";
export import "memory";
export import "algorithms";
```

原书的 `import "iostream";` 是直接导入头文件单元：先把头文件编译好，再导入其中的内容。
编译器还需要知道这个引号路径对应哪个预编译文件；它不是按具名模块的名称查找。
下面改用实际构建的 `tour_facilities` 和项目头文件说明这两种做法。它们都使用自己的名称。

原书把自建模块放在最后考虑，因为需要自己选择、组织和构建声明。完成后，可以给其他程序共享使用。

先包含 A.3 中的头文件，再选择要提供给使用者的声明。
`module;` 到具名模块声明之间叫全局模块片段。把标准头文件放在这里处理，能保留这些声明原有的归属，不让它们变成应用模块自己的声明。

原书在 2022 年建议使用模块名 `std`。按现在的规则，`std`、`std2022` 等名称留给标准库实现，应用程序不能自己定义。
具体来说，模块名的第一段如果是 `std`，后面没有字符或只有数字，就受到这个限制。

即使写了这种保留名称，标准也不要求编译器必须报错；本机编译器会给出警告。
使用标准库提供的 `std` 模块是正常用法，自己定义同名模块则不符合规则。

原书的 `export istream;` 等行没有写出完整声明，不能这样导出名称。
下面的错误已放进完整模块中编译确认。

```cpp
// 编译错误：导出语句没有写出完整声明。
module;
#include <iostream>
export module invalid_exports;
export istream;
export ostream;
export iostream;
```

实际报错包含 `a type specifier is required for all declarations`，意思是声明缺少类型说明。
可以写完整的导出声明，也可以导出 `using` 声明，或自己定义一个调用接口。只改正头文件名称，还不能修好这些语法错误。

完整示例由两个文件组成。
最低标准：C++20；模块名采用 `tour_facilities`。

接口文件：[导出选定声明](../examples/20_standard_library_modules/tour_facilities.cppm)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.4；原书第 278—279 页，PDF 第 291—292 页。
// 本例：先处理标准头文件，再用 using 挑选要提供给导入者的名称。

// 先在全局模块片段处理标准头文件，让这些声明保留原有归属，不属于应用模块。
module;
#include <algorithm>
#include <array>
#include <iostream>

// 应用模块要使用自己的名称；std、std2022 等名称留给标准库实现使用。
export module tour_facilities;

// 只有这里明确导出的声明，使用者导入模块后才能看到。
export namespace tour {
    using std::array;
    using std::sort;
    using std::cout;

    // 输出字符和字符串还要用到非成员 operator<<；只导出 cout 对象不够。
    using std::operator<<;
}
```

主程序：[使用自定义模块](../examples/20_standard_library_modules/20_04_named_library_exports.cpp)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.4；原书第 278—279 页，PDF 第 291—292 页。
// 本例：导入自己命名的模块，并让输出表达式能找到所需运算符。

import tour_facilities;

// 把 tour 中的输出运算符引入当前作用域，让下面的输出表达式能找到它。
using tour::operator<<;

int main()
{
    tour::array<int, 3> values{3, 1, 2};

    // 这里直接用数组指针遍历，模块就不必另导出内部迭代器所需的运算符。
    // 从 data() 开始，到 data()+size() 之前结束，正好覆盖全部元素。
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

模块名和命名空间名是两回事；定义模块不会自动创建同名命名空间。
本例自己定义 `tour` 命名空间，并导出其中的 `using` 声明。主程序还要把输出字符所需的非成员运算符引入当前作用域。

把一个容器名称导出后，使用它的某些操作仍可能需要其他声明。
这里直接用数组指针遍历，就不用另外导出内部迭代器的运算符。
这个模块只示范怎样挑选和提供名称，没有实现整套标准库模块。

```bash
"${tour_apple[@]}" -UNDEBUG --precompile "$tour_sources/tour_facilities.cppm" \
  -o tour_facilities.pcm
"${tour_apple[@]}" -c tour_facilities.pcm -o tour_facilities.o
"${tour_apple[@]}" -UNDEBUG -fmodule-file=tour_facilities=tour_facilities.pcm \
  "$tour_sources/20_04_named_library_exports.cpp" tour_facilities.o \
  -o 20_04_named_library_exports
./20_04_named_library_exports
```

另一种做法是把 A.3 的六个头文件分别编译成头文件单元（header unit），再用 `export import` 把其中的声明提供出去。
这样可以少写一些导出声明，但仍要先为每个头文件生成预编译文件。

原书用 `import "iostream";` 导入头文件单元。
本例改用项目中已有的头文件，并在命令里明确指定它的位置和 BMI。

直接导入头文件单元时，其中的宏也会可见，还可能提供头文件规定的全局名称。
这一点与具名模块不同：具名模块不会把宏传给导入者。

下面用三个文件完整演示这种做法，模块使用自己的名称。
最低标准：C++20；本机工具把头文件单元支持列为实验功能。

头文件：[头文件单元的声明与宏](../examples/20_standard_library_modules/header_values.hpp)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
// 本例：头文件单元同时定义函数和宏，用来比较再导出后的可见性。

#ifndef TOUR_HEADER_VALUES_HPP
#define TOUR_HEADER_VALUES_HPP

#define TOUR_HEADER_UNIT_NUMBER 7

namespace tour {
    // 返回编译头文件单元时由宏确定的整数；调用者不用再看到宏定义。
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
// 本例：导入已编译的头文件单元，再把其中的声明提供给使用者。

// 使用者要按这里的模块名导入；编译器不会根据文件名自动确定模块名。
export module tour_header;

// 让导入者也能使用头文件单元里的声明，但头文件中的宏不会传过去。
export import "header_values.hpp";
```

主程序：[检查再导出的宏边界](../examples/20_standard_library_modules/20_04_header_unit_reexport.cpp)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.4；原书第 279 页，PDF 第 292 页。
// 本例：经过具名模块后仍能调用头文件中的函数，但看不到其中的宏。

#include <cassert>
#include <iostream>

// 模块把函数声明提供给调用者；函数体中使用的宏在构建头文件单元时就已展开。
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

先编译头文件，生成 BMI；然后编译 `tour_header`，让它把头文件里的声明提供给导入者。
主程序可以调用函数，但看不到头文件里的宏。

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

`-Wno-experimental-header-units` 只关闭“头文件单元仍是实验功能”的提示。
普通源码中的其他警告仍当作错误处理。

原书认为，使用头文件单元通常比反复处理头文件文本更快；组织好具名模块还可能进一步加快编译。
实际效果仍取决于工具、缓存和构建方式，本章没有测量耗时。

## A.5 建议（Advice）

来源：原书第 279 页；PDF 第 292 页。

下面按原书顺序列出五条建议，并指出今天需要修正的地方。

| 编号 | 建议及条件 | 原书位置 |
|---|---|---|
| 1 | 标准库已提供模块时，优先直接使用。 | §A.2 |
| 2 | 工具支持时使用模块；还不支持时，按 A.3 包含头文件。 | §A.3 |
| 3 | 两种方式都可用时，优先使用具名模块。 | §A.4 |
| 4 | 旧代码需要全局 C 名称时导入 `std.compat`；需要宏时仍包含对应头文件。 | §A.1 |
| 5 | 避免宏。 | §A.1；CG ES.30、ES.31 |

原书第 4 条把宏和全局 C 名称一起讨论，但其中关于宏的说法与 A.1 冲突。
按今天的规则，`std.compat` 能提供兼容的全局名称，但它也是具名模块，不会提供宏。

本节与 A.4 对照：直接导入一个头文件单元，检查这次宏是否可见。
这里用宏只是为了展示导入规则，平时写常量优先用 `constexpr`。

头文件：[宏与类型化常量](../examples/20_standard_library_modules/advice_values.hpp)。

```cpp
// 对应《A Tour of C++》第 3 版 §A.5；原书第 279 页，PDF 第 292 页。
// 本例：为直接导入示例提供一个宏和同值的 constexpr 常量。

#ifndef TOUR_ADVICE_VALUES_HPP
#define TOUR_ADVICE_VALUES_HPP

// 这个宏只用来演示头文件单元；通常优先用 constexpr 写常量。
#define TOUR_HEADER_UNIT_VALUE 42

// 用宏的值初始化这个常量；之后按有类型、有作用域的常量使用它。
inline constexpr int kAdviceValue = TOUR_HEADER_UNIT_VALUE;

#endif
```

完整示例：[直接导入的宏可见性](../examples/20_standard_library_modules/20_05_header_unit_macro_visibility.cpp)。
最低标准：C++20；需要编译器的头文件单元支持。

```cpp
// 对应《A Tour of C++》第 3 版 §A.5；原书第 279 页，PDF 第 292 页。
// 本例：直接导入头文件单元时，宏也会可见。

#include <cassert>
#include <iostream>

import "advice_values.hpp";

#ifndef TOUR_HEADER_UNIT_VALUE
#error a directly imported header unit must expose this macro
#endif

int main()
{
    // 宏先被替换成代码；constexpr 常量有自己的类型和作用域。
    // 这个宏名会被替换成整数 42；宏名本身不是一个有类型的变量。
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

宏会先被替换成代码，`constexpr` 常量则有自己的类型和作用域。
本例中它们的值都是 42，但编译器处理它们的方式不同。

本章已编译运行 5 个主要示例和 2 个补充程序，检查了输出、头文件与模块同时使用的情况，以及直接导入和再导出时宏是否可见。
这些结果只说明本章示例在所列配置下可用，不能说明所有编译器都支持它们，也不能说明整套 C++23 接口都已实现。

原书引用：[Minimal module support for the standard library，P2412R0](https://wg21.link/P2412R0)。
相关规则：[Clang 标准 C++ 模块文档](https://clang.llvm.org/docs/StandardCPlusPlusModules.html)。
宏建议：[C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Res-macros)。
