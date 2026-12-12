# 第 9 章 标准库概览（Library Overview）

> 原书题辞：Why waste time learning when ignorance is instantaneous? — Hobbes

依据《A Tour of C++》第三版（2022 年出版，2023 年版权）。
来源：书中第 119—124 页；PDF 第 132—137 页。

原书以 C++20 为背景，也讨论了部分当时计划中的 C++23 设施。
本教程保留全部编号与建议，并另行标明后续标准的补充。

完整示例保留 `import std;`，由 CMake 准备标准库模块接口。
本章模块程序使用 LLVM 20 的官方 libc++ 模块，
按 C++23 及所列最低标准编译运行，启用常见警告、将警告视为错误，并开启断言。

原书与当前标准的区别：C++23 模块见 §9.3.3。
`range_value_t` 的所属头文件及 C 声明可见性见 §9.3.4。

从本教程目录执行，可选择各节链接中的源码：

```bash
cmake -B build
cmake --build build --target 09_01_library_reuse_with_sort_and_unique
ctest --test-dir build --output-on-failure -R "^(09_01_library_reuse_with_sort_and_unique)$"
```

原书片段保留类型、任务和数据；省略的应用接口在相邻文字中说明。
除显式头文件或完整程序外，标准库片段以 `import std;`、`using namespace std;` 为上下文；字面量后缀需另引入相应子命名空间。
下方完整补充示例用于补全输入、资源管理或展示边界，不等于逐字原书实现。

## 9.1 简介（Introduction）

来源：书中第 119—120 页；PDF 第 132—133 页。

实际程序通常会使用库。
第 1—8 章介绍语言，第 9—18 章概览标准库。
先掌握常用设施，再按任务深入其细节。

标准库规范占 ISO C++ 标准的三分之二以上。
优先复用标准库已有的设计、实现与维护成果。
完整的标准库实现应提供这些设施，但当前工具链仍可能缺少部分功能。

GUI、Web、数据库及行业基础库通常由其他库提供。
本书只介绍 ISO 标准库，使讲解不依赖特定环境，示例也便于移植。
开发时还应了解所在环境提供的专用库。

完整补充示例：[实现文件](../examples/09_standard_library/09_01_library_reuse_with_sort_and_unique.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §9.1；原书第 119—120 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::vector<int> values{3, 1, 3, 2};
    // 使用库算法完成排序与相邻去重，无需自行实现数据结构。
    std::ranges::sort(values);
    const auto tail = std::ranges::unique(values);
    values.erase(tail.begin(), tail.end());
    assert((values == std::vector<int>{1, 2, 3}));
    for (int value : values) std::cout << value << ' ';
    std::cout << '\n';
}
```

实际输出：

```text
1 2 3 
```

## 9.2 标准库组件（Standard-Library Components）

来源：书中第 120—121 页；PDF 第 133—134 页。

标准库提供常用的基础数据结构，以及操作这些结构的算法。
STL 支持扩展，用户可以添加符合接口要求的容器和算法。
原书引用 [Stepanov,1994] 说明 STL 的出处；标准范围以 [C++,2020] 为背景。

这些组件通常满足三个条件：用途广泛、通用且无明显额外开销、基础用法容易学习。

| 类别 | 设施与后续章节 |
|---|---|
| 运行期语言支持 | 分配、异常、运行期类型信息 |
| C 标准库 | 经过少量调整，减少违反类型规则的用法 |
| 字符串 | 国际字符类型、本地化、只读子串视图；第 10 章 |
| 正则表达式 | 模式匹配；§10.4 |
| I/O 流与格式化 | 支持类型扩展，以及流、缓冲、locale、字符集；第 11 章 |
| 文件系统 | 可移植的路径与文件操作；§11.9 |
| STL 容器与算法 | vector、map、find、sort、merge；第 12—13 章 |
| ranges | 范围、views、生成序列、管道；第 14 章 |
| concepts | 基础类型与范围的约束；§14.5 |
| 数值计算 | 数学函数、复数、算术向量、常量、随机数；第 17 章 |
| 并发 | 线程与锁，其他库可据此定义更多并发模型；第 18 章 |
| 协程 | 同步及异步协程；§18.6 |
| 并行算法 | STL 与部分数值算法的并行版本 |
| 通用与元编程工具 | 类型函数、pair、variant、optional；第 15—16 章 |
| 智能指针 | unique_ptr、shared_ptr；§15.2.1 |
| 特定容器 | array、bitset、tuple；§15.3 |
| 时间与时长 | time_point、system_clock；§16.2.1 |
| 日历与时区 | month、time_zone；§16.2.2—16.2.3 |
| 单位字面量后缀 | ms、i 等；§6.6 |
| 序列视图 | views、string_view、span |

这里列出的范围生成方式，并不表示 C++20 已提供 `std::generator`。
后者属于 C++23；协程的语言机制则自 C++20 引入。

完整补充示例：[实现文件](../examples/09_standard_library/09_02_representative_library_components.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §9.2；原书第 120—121 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    auto owner = std::make_unique<std::vector<int>>(std::initializer_list<int>{2, 4, 6});
    // span 借用容器中的元素，容器的寿命由 unique_ptr 控制。
    std::span<const int> view{*owner};
    std::optional<int> sum{0};
    for (int value : view) *sum += value;
    const std::complex<double> number{3, 4};
    using namespace std::chrono_literals;
    const auto duration = 2s + 500ms;
    assert(sum.value() == 12 && duration.count() == 2500);
    std::cout << "sum: " << *sum << "; norm: " << std::norm(number)
              << "; milliseconds: " << duration.count() << '\n';
}
```

实际输出：

```text
sum: 12; norm: 25; milliseconds: 2500
```

## 9.3 标准库组织（Standard-Library Organization）

来源：书中第 121—121 页；PDF 第 134—134 页。

标准库设施定义在 `std` 及其子命名空间中。
包含头文件或导入标准库模块，可以使声明可见。
让声明可见与允许使用未限定名称，是两件不同的事。

完整补充示例：[实现文件](../examples/09_standard_library/09_03_qualified_library_organization.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §9.3；原书第 121—121 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // 头文件提供声明，std:: 指明声明所属命名空间。
    const std::list<std::string> messages{"War is Peace", "Freedom is Slavery"};
    assert(messages.size() == 2);
    std::cout << messages.front() << '\n';
}
```

实际输出：

```text
War is Peace
```

### 9.3.1 命名空间（Namespaces）

来源：书中第 121—122 页；PDF 第 134—135 页。

**原书片段与必要补全**（书第121—122页）。

```cpp
std::string sheep{"Four legs Good; two legs Baaad!"};
std::list<std::string> slogans{"War is Peace", "Freedom is Slavery", "Ignorance is Strength"};
using namespace std;
string s{"C++ is a general-purpose programming language"};
using namespace std::literals::complex_literals;
auto z2 = 2.0+3i; // 原书2+3i混用int/double；为通过当前标准接口而更正。
```

保留原书的字符串数据与三条标语。PDF 第135页的 `2+3i` 即便引入后缀，仍因 int 与 complex<double> 的模板推导冲突而失败；这里明确更正为 `2.0+3i`。using namespace std 是书中为简短示例采用的约定；完整例用受限的作用域与限定名演示名称控制。


使用 `std::string` 等限定名，可以明确名称的来源。
在局部使用 `using std::string`，可以减少重复限定。
书中常省略头文件与限定名；编写独立程序时必须补齐。

避免在全局或公共头文件中使用 `using namespace std`。
使用以下子命名空间中的名称时，需要显式限定或引入。

| 命名空间 | 内容 |
|---|---|
| std::chrono | 时间设施，含 chrono_literals |
| std::literals::chrono_literals | y、d、h、min、ms、ns、s、us |
| std::literals::complex_literals | i、if、il |
| std::literals::string_literals | string 后缀 s |
| std::literals::string_view_literals | string_view 后缀 sv |
| std::numbers | 数学常量 |
| std::pmr | 多态内存资源 |

字面量后缀放在子命名空间中，便于控制与其他库的名称冲突。
可按需要引入多个后缀集合；相同后缀仍可能产生歧义。

下面补齐原书错误示例的上下文；编译器已确认拒绝该程序：

```cpp
// 编译错误：没有引入 complex_literals，i 后缀不可见。
#include <complex>
int main()
{
    const auto number = 2.0 + 3i;
    (void)number;
}
```

完整补充示例：[实现文件](../examples/09_standard_library/09_03_01_scoped_literals_and_namespaces.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §9.3.1；原书第 121—122 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    using namespace std::literals::string_literals;
    using namespace std::literals::string_view_literals;
    using namespace std::literals::complex_literals;
    using namespace std::literals::chrono_literals;
    // 后缀不能写成 std::s；只在所需作用域引入它们。
    const auto text = "Cat"s;
    const auto view = "Dog"sv;
    const auto number = 2.0 + 3i;
    const auto delay = 2s;
    std::pmr::monotonic_buffer_resource resource;
    std::pmr::string buffered{"text", &resource};
    assert(text.size() == 3 && view.size() == 3 && number.imag() > 2.99 && number.imag() < 3.01);
    std::cout << text << ' ' << view << "; seconds: " << delay.count()
              << "; pi > 3: " << std::boolalpha << (std::numbers::pi > 3)
              << "; pmr: " << buffered << '\n';
}
```

实际输出：

```text
Cat Dog; seconds: 2; pi > 3: true; pmr: text
```

### 9.3.2 ranges 命名空间（The ranges namespace）

来源：书中第 122—123 页；PDF 第 135—136 页。

传统算法用迭代器对表示序列，ranges 算法还能接收整个范围。
`std::sort` 与 `std::ranges::sort` 的组织方式不同。
后者是定制点对象；同时导入两个命名空间，会使同名的 sort 产生歧义。

使用 `std::ranges::sort(v)` 或局部 `using std::ranges::sort`。
仅导入 `std` 时，`sort(v)` 没有匹配的重载。
应显式选择范围算法，避免同时广泛导入两个命名空间。

下面补齐原书错误示例的上下文；编译器已确认拒绝该程序：

```cpp
// 编译错误：同时导入两个命名空间使 sort 名称产生歧义。
#include <algorithm>
#include <vector>
using namespace std;
using namespace std::ranges;
int main()
{
    vector<int> values{3, 1, 2};
    sort(values.begin(), values.end());
    sort(values);
}
```

完整补充示例：[实现文件](../examples/09_standard_library/09_03_02_iterator_and_range_sort_names.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §9.3.2；原书第 122—123 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::vector<int> traditional{3, 1, 2};
    std::vector<int> ranged = traditional;
    // 传统算法接受迭代器对，ranges 算法也接受整个范围。
    std::sort(traditional.begin(), traditional.end());
    std::ranges::sort(ranged);
    {
        using std::ranges::sort;
        sort(ranged);
    }
    assert(traditional == ranged);
    std::cout << "traditional == ranges: " << std::boolalpha << (traditional == ranged) << '\n';
}
```

实际输出：

```text
traditional == ranges: true
```

### 9.3.3 模块（Modules）

来源：书中第 123—123 页；PDF 第 136—136 页。

**原书片段与必要补全**（书第123页）。

```cpp
import std;
using namespace std;
```

原书采用当时预测将进入 C++23 的 std 模块。实际 C++23 标准库提供 std 与 std.compat；前者不导出预处理宏。下方完整例的实际模块／兼容入口由附录 A 的工具链配置决定。


原书写于 2022 年，当时还没有标准库命名模块。
作者预测 `std` 模块将在 C++23 标准化；
最终 C++23 规定了 `std` 与 `std.compat`。

`import std;` 引入 `std` 的可导入声明。
`std.compat` 还提供 C 库兼容的全局声明。
使用模块需要编译器、标准库及构建配置共同支持。

本教程的普通运行补充实际导入 `std` 模块。
头文件兼容方式在构建目录生成，需显式开启。
实际构建流程见附录 A 和项目 README。

完整补充示例：[实现文件](../examples/09_standard_library/09_03_03_cpp23_module_or_header_access.cpp)。完整模块补充：C++23；不含模块导入：C++23。

```cpp
// 对应《A Tour of C++》第三版 §9.3.3；原书第 123—123 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // 本例实际导入标准库模块；兼容头文件构建由 CMake 显式启用。
    const std::string message{"standard declarations available"};
    assert(!message.empty());
    std::cout << message << '\n';
    std::cout << "C++23 standard library modules: require toolchain configuration\n";
}
```

实际输出：

```text
standard declarations available
C++23 standard library modules: require toolchain configuration
```

### 9.3.4 头文件（Headers）

来源：书中第 123—124 页；PDF 第 136—137 页。

头文件的划分受标准库历史影响，不一定严格按功能分组。
下表保留原书列出的内容，并修正两项名称所属的头文件。

| 头文件 | 主要声明 | 后续章节 |
|---|---|---|
| algorithm | copy、find、sort | 13 |
| array | array | 15.3.1 |
| chrono | duration、time_point、month、time_zone | 16.2 |
| cmath | sqrt、pow | 17.2 |
| complex | complex、sqrt、pow | 17.4 |
| concepts | floating_point、copyable、predicate、invocable | 14.5 |
| filesystem | path | 11.9 |
| format | format | 11.6.2 |
| fstream | fstream、ifstream、ofstream | 11.7.2 |
| functional | function、greater_equal、hash | 16 |
| future | future、promise | 18.5 |
| ios | hex、dec、scientific、fixed、defaultfloat | 11.6.1 |
| iostream | istream、ostream、cin、cout | 11 |
| map | map、multimap | 12.6 |
| memory | unique_ptr、shared_ptr、allocator | 15.2.1 |
| random | default_random_engine、normal_distribution | 17.5 |
| ranges | sized_range、subrange、take、split、iterator_t | 14 |
| regex | regex、smatch | 10.4 |
| string | string、basic_string | 10.2 |
| string_view | string_view | 10.3 |
| set | set、multiset | 12.8 |
| sstream | istringstream、ostringstream | 11.7.3 |
| stdexcept | length_error、out_of_range、runtime_error | 4.2 |
| tuple | tuple、get、tuple_size | 15.3.4 |
| thread | thread | 18.2 |
| unordered_map | unordered_map、unordered_multimap | 12.6 |
| utility | move、swap、pair | 16 |
| variant | variant | 15.4.1 |
| vector | vector | 12.2 |

原表把 `range_value_t` 列在 functional 下。
应使用 `<ranges>` 中的 `std::ranges::range_value_t`。
范围算法 `take`、`split` 位于 `std::views`。

C 头文件如 `<stdlib.h>` 也存在。
对应的 `<cstdlib>` 保证在 `std` 中提供相关声明。
可移植程序不应依赖这些声明同时出现在全局命名空间。

完整补充示例：[实现文件](../examples/09_standard_library/09_03_04_explicit_headers_and_c_library_names.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §9.3.4；原书第 123—124 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    const std::vector<int> values{1, 2, 3};
    // 显式包含各名称所属的标准头文件，不依赖间接包含。
    const auto position = std::find(values.begin(), values.end(), 2);
    assert(position != values.end());
    std::cout << "found: " << *position << "; abs: " << std::abs(-4)
              << "; sqrt: " << std::sqrt(9.0) << '\n';
}
```

实际输出：

```text
found: 2; abs: 4; sqrt: 3
```

## 9.4 建议（Advice）

来源：书中第 124—124 页；PDF 第 137—137 页。

1. 复用库，不要重复实现已有设施；§9.1。 [CG: SL.1.]
2. 可选择时，优先使用标准库；§9.1。 [CG: SL.2]
3. 标准库并非适合一切任务；§9.1。
4. 不使用模块时，包含适当头文件；§9.3.1。
5. 标准库设施定义在 `std` 中；§9.3.1。 [CG: SL.3]
6. 使用 ranges 时，显式限定算法名称；§9.3.2。
7. 工具链具备支持时，优先导入模块；§9.3.3。

第 7 条仍保留原书的模块建议；本教程的独立示例采用头文件方式。

完整补充示例：[实现文件](../examples/09_standard_library/09_04_reuse_scoped_range_algorithm.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §9.4；原书第 124—124 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::vector<int> values{9, 2, 5};
    // 显式选择标准范围算法，并包含标准要求的头文件。
    std::ranges::sort(values);
    assert(values.front() == 2);
    std::cout << "standard library minimum: " << values.front() << '\n';
}
```

实际输出：

```text
standard library minimum: 2
```
