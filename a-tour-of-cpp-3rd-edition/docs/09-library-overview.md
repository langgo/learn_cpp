# 第 9 章 标准库概览（Library Overview）

> 原书题辞：Why waste time learning when ignorance is instantaneous? — Hobbes

依据《A Tour of C++》第三版（2022 年出版，2023 年版权）。
来源：书中第 119—124 页；PDF 第 132—137 页。

原书以 C++20 为背景，也提到当时计划加入 C++23 的一些功能。
本教程保留原书的章节编号和全部建议；后来加入标准的内容会单独注明。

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

原书片段保留原来的类型、任务和数据；原例没有给出的应用接口会在旁边说明。
没有写出头文件的短片段，默认已经有 `import std;` 和 `using namespace std;`。使用字面量后缀前，还要引入对应的子命名空间；完整程序按自身列出的入口构建。
下面的完整示例补上输入、资源释放和错误处理，帮助实际运行检查；新增部分不算原书代码。

## 9.1 简介（Introduction）

来源：书中第 119—120 页；PDF 第 132—133 页。

实际程序通常会使用库。
第 1—8 章介绍语言，第 9—18 章概览标准库。
先学会常用的容器和算法，再根据要做的任务查具体用法。

标准库规范占 ISO C++ 标准的三分之二以上。
标准库已经提供的容器和算法，优先直接使用，减少重复编写和维护代码。
标准要求完整的标准库提供这些功能，但实际安装的编译器和库仍可能缺少一部分。

GUI、Web、数据库及行业基础库通常由其他库提供。
本书只介绍 ISO 标准库，方便在不同环境中学习和运行同类示例。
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

    // 先把整数排成升序，让重复值相邻，再用库算法去重。
    std::ranges::sort(values);

    // unique 把不同值放到前面，返回后面要删的范围；erase 之前，容器大小还没变。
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
也可以自己编写容器和算法；只要满足相应的接口要求，就能与 STL 中的其他组件配合。
原书引用 [Stepanov,1994] 说明 STL 的出处；标准范围以 [C++,2020] 为背景。

这些组件用于常见任务，能处理多种数据类型，基础用法也比较容易学习；通用接口通常不会带来明显的额外开销。

| 类别 | 设施与后续章节 |
|---|---|
| 运行期语言支持 | 分配内存、处理异常、查询运行期类型信息 |
| C 标准库 | 经过少量调整，减少违反类型规则的用法 |
| 字符串 | 保存字符，支持不同字符类型和本地化，也能只读取已有子串；第 10 章 |
| 正则表达式 | 按模式检查或查找文本；§10.4 |
| I/O 流与格式化 | 读写文本和值，自定义类型也能接入；支持缓冲、locale 和字符集；第 11 章 |
| 文件系统 | 处理路径、访问文件和目录；不同平台使用同一组接口；§11.9 |
| STL 容器与算法 | vector、map、find、sort、merge；第 12—13 章 |
| ranges | 操作整个序列，用 views 读取或变换序列，再用管道组合操作；第 14 章 |
| concepts | 检查类型或范围是否支持所需操作；§14.5 |
| 数值计算 | 数学函数、复数、算术向量、常量、随机数；第 17 章 |
| 并发 | 线程与锁，其他库可据此定义更多并发模型；第 18 章 |
| 协程 | 同步及异步协程；§18.6 |
| 并行算法 | STL 与部分数值算法的并行版本 |
| 通用与元编程工具 | 类型函数、pair、variant、optional；第 15—16 章 |
| 智能指针 | 用 unique_ptr、shared_ptr 管理对象并决定何时释放；§15.2.1 |
| 特定容器 | array、bitset、tuple；§15.3 |
| 时间与时长 | time_point、system_clock；§16.2.1 |
| 日历与时区 | month、time_zone；§16.2.2—16.2.3 |
| 单位字面量后缀 | ms、i 等；§6.6 |
| 序列视图 | 用 views、string_view、span 访问已有序列，注意原数据是否仍有效 |

表中提到生成序列，但 C++20 还没有 `std::generator`。
`std::generator` 在 C++23 才加入；编写协程所需的语言支持从 C++20 开始提供。

完整补充示例：[实现文件](../examples/09_standard_library/09_02_representative_library_components.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §9.2；原书第 120—121 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    auto owner = std::make_unique<std::vector<int>>(std::initializer_list<int>{2, 4, 6});

    // span 直接读取 owner 中的整数，不复制或释放；读取期间 owner 管理的 vector 必须还在。
    std::span<const int> view{*owner};

    // sum 一开始就保存 0，所以能用 *sum 累加；空 optional 不能这样解引用。
    std::optional<int> sum{0};
    for (int value : view) *sum += value;
    const std::complex<double> number{3, 4};
    using namespace std::chrono_literals;

    // 2 秒加 500 毫秒后，结果按毫秒计数，count() 就是 2500。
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

标准库的名字放在 `std` 或它的子命名空间里。
先包含对应头文件，或导入标准库模块，编译器才知道这些库名字的声明。
取得声明后，通常还要写出 `std::string` 这样的完整名字；`using` 才能让作用域里直接写 `string`。

完整补充示例：[实现文件](../examples/09_standard_library/09_03_qualified_library_organization.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §9.3；原书第 121—121 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    // 模块提供这些声明，std:: 告诉编译器使用标准库中的名字。
    const std::list<std::string> messages{"War is Peace", "Freedom is Slavery"};

    assert(messages.size() == 2);

    // front() 不检查容器是否为空；这里已经放入两条消息，所以能读取第一条。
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
auto z2 = 2.0+3i; // 原书的 2+3i 混用了 int 和 double，当前接口不能匹配；这里改成 2.0+3i。
```

原书的字符串数据和三条标语都保留。
PDF 第135页的 `2+3i` 即使引入后缀也不能编译：int 与 complex<double> 无法推导成运算符模板要求的同一种类型，所以这里改为 `2.0+3i`。
书中为简短示例使用 using namespace std；完整例只在需要的作用域引入名字，或直接写出 std::。


写出 `std::string`，读代码时就能知道这是标准库的字符串。
在需要的局部作用域写 `using std::string`，之后就能直接写 `string`。
书中的短片段常省略头文件和 `std::`；把片段写成独立程序时，要补上这些条件。

全局作用域和公共头文件中避免使用 `using namespace std`，以免给使用者引入同名冲突。
使用以下子命名空间中的名称时，需要显式限定或引入。

| 命名空间 | 内容 |
|---|---|
| std::chrono | 处理时间与时长，包含 chrono_literals |
| std::literals::chrono_literals | y、d、h、min、ms、ns、s、us |
| std::literals::complex_literals | i、if、il |
| std::literals::string_literals | string 后缀 s |
| std::literals::string_view_literals | string_view 后缀 sv |
| std::numbers | 数学常量 |
| std::pmr | 让容器使用指定的内存资源分配和释放存储 |

字面量后缀各有对应的子命名空间，程序可以只引入需要的后缀，减少与其他库重名。
可以引入多组后缀；如果同一写法仍对应多个候选，编译器就可能无法确定调用哪一个。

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

    // 使用 s 等后缀前先引入对应命名空间，后缀本身不能写成 std::s。
    const auto text = "Cat"s;

    // sv 直接读取 Dog 的字面量字符，不复制；这些字符会一直存在到程序结束。
    const auto view = "Dog"sv;
    const auto number = 2.0 + 3i;
    const auto delay = 2s;
    std::pmr::monotonic_buffer_resource resource;

    // buffered 会先销毁，resource 后销毁，所以字符串释放存储时资源对象仍在。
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

调用传统算法时给出序列的首尾位置；调用 ranges 算法时，也可以直接传整个容器。
`std::sort` 与 `std::ranges::sort` 的组织方式不同。
`std::ranges::sort` 是一个可调用的定制点对象，不是 `std::sort` 的另一组普通函数重载。把两个命名空间都引入后，直接写 `sort` 会让编译器遇到同名候选，无法确定使用哪一个。

使用 `std::ranges::sort(v)` 或局部 `using std::ranges::sort`。
只引入 `std` 时，`sort` 仍要求首尾迭代器，直接传 `v` 找不到匹配的函数。
写出完整名字或局部引入需要的 `sort`，避免同时把两个命名空间的所有名字引入。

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

    // std::sort 需要首尾位置；std::ranges::sort 可以直接接收整个 vector。
    std::sort(traditional.begin(), traditional.end());
    std::ranges::sort(ranged);
    {
        // 这个块里可以直接写 sort；离开块后，要再次写出 std::ranges::sort。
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

这个片段使用原书预计加入 C++23 的 std 模块。
下面完整示例的模块或头文件兼容构建方式，按附录 A 的配置选择；宏仍要从对应头文件取得。


原书写于 2022 年，当时还没有标准库命名模块。
作者预测 `std` 模块将在 C++23 标准化；
最终 C++23 规定了 `std` 与 `std.compat`。

写 `import std;` 后，就能使用 std 模块提供的库声明。
`std.compat` 另外提供 C 库对应的全局名字，方便兼容已有代码。
要成功导入模块，编译器、标准库和构建配置都要支持它。

本教程这些完整补充示例实际使用 `std` 模块。
如果要改用头文件兼容方式，需要明确开启；构建时会在构建目录生成对应版本。
实际构建流程见附录 A 和项目 README。

完整补充示例：[实现文件](../examples/09_standard_library/09_03_03_cpp23_module_or_header_access.cpp)。完整模块补充：C++23；不含模块导入：C++23。

```cpp
// 对应《A Tour of C++》第三版 §9.3.3；原书第 123—123 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。

// std 模块不提供 assert 宏，仍要包含 cassert 才能使用它。
#include <cassert>

import std;

int main()
{
    // 本例通过模块取得库声明；要改成头文件构建，需在 CMake 中明确开启兼容方式。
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

标准库头文件保留了历史上的划分，一个功能需要的名字不一定都在同一个头文件里。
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
需要这个类型别名时，应包含 `<ranges>` 并使用 `std::ranges::range_value_t`。
`take` 和 `split` 用来创建视图，是 `std::views` 中的范围适配器。

C 头文件如 `<stdlib.h>` 也存在。
包含对应的 `<cstdlib>`，标准保证可以通过 `std::` 使用相关名字。
不要假定 `<cstdlib>` 也一定提供不带 `std::` 的全局名字，这一点可能因实现而不同。

完整补充示例：[实现文件](../examples/09_standard_library/09_03_04_explicit_headers_and_c_library_names.cpp)。完整模块补充：C++23；不含模块导入：C++11。

```cpp
// 对应《A Tour of C++》第三版 §9.3.4；原书第 123—124 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    const std::vector<int> values{1, 2, 3};

    // 改用头文件时，要直接包含 find、abs、sqrt 各自对应的头文件，不靠其他头文件顺便引入。
    const auto position = std::find(values.begin(), values.end(), 2);

    // end() 没有可读取的元素；这里先确认找到 2，再读取 position 指向的值。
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

1. 库里已经有需要的容器或算法时，直接复用，减少重复编写；§9.1。 [CG: SL.1.]
2. 有多个库都能完成任务时，优先考虑标准库；§9.1。 [CG: SL.2]
3. 标准库解决不了所有任务，还要按实际需求选择其他库；§9.1。
4. 不导入模块时，包含用到的库名字对应的头文件；§9.3.1。
5. 使用标准库名字时，写出 `std::` 或在合适的局部作用域引入；§9.3.1。 [CG: SL.3]
6. 使用 ranges 算法时，写出 `std::ranges::`，避免同名算法造成冲突；§9.3.2。
7. 编译器、库和构建配置都支持时，优先考虑导入模块；§9.3.3。

第 7 条保留原书的模块建议。本章完整示例保留模块入口；需要头文件兼容方式时，按构建配置明确开启。

完整补充示例：[实现文件](../examples/09_standard_library/09_04_reuse_scoped_range_algorithm.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 对应《A Tour of C++》第三版 §9.4；原书第 124—124 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>

import std;

int main()
{
    std::vector<int> values{9, 2, 5};

    // 写出完整名字，明确调用范围排序；头文件构建还要包含对应头文件。
    std::ranges::sort(values);

    // 容器非空且已排成升序，第一个元素应是最小值 2。
    assert(values.front() == 2);

    std::cout << "standard library minimum: " << values.front() << '\n';
}
```

实际输出：

```text
standard library minimum: 2
```
