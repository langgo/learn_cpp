# 第 14 章 范围（Ranges）

> 原书题辞：The strongest arguments prove nothing so long as the conclusions are not verified by experience. — Roger Bacon

来源：*A Tour of C++* 第三版，2022 年出版，2023 年版权。

本章对应原书第 185—194 页；PDF 第 198—207 页。

正文保留原书 C++20 主线；后续补充明确标记版本。
完整代码使用显式标准头文件，按 C++23 实际编译运行。
输出为本机实际结果；源文件与代码块内容一致。

本章完整运行补充保留 `import std;`，按 C++23 标准库模块编译。
宏所需头文件可以共存，头文件兼容模式需显式启用。

## 14.1 引言（Introduction）

原书第 185—186 页；PDF 第 198—199 页。

**原书包装（第 186 页）：**片段假定已有双迭代器版本 `my_sort`。

```cpp
import std;
using namespace std;
using namespace std::ranges;

template<forward_range R>
    requires sortable<iterator_t<R>>
void my_sort(R& r)
{
    return my_sort(r.begin(), r.end());
}
```

这里的约束是否足够，取决于被调用的旧算法。
原书没有给出它的实现。若底层采用 `sort`，应把约束收紧到随机访问范围。
下方完整示例选择 `ranges::sort`，属于这个条件下的补全；CPO 也兼容非成员 begin/end。

标准库同时提供传统算法和受概念约束的范围算法。
范围版本位于 `std::ranges`，用概念描述参数要求。
相关范围工具由 `<ranges>` 提供，排序仍需 `<algorithm>`。

范围（range）将传统的首尾迭代器表示推广为首迭代器与哨兵。
哨兵（sentinel）表示结束条件，类型可以不同于迭代器。
常见的范围表示有三种。

| 表示 | 含义与实现方式 |
|---|---|
| 首迭代器与尾迭代器 | 传统半开区间，可用 `subrange` 包装 |
| 首迭代器与数量 | 用 `counted_iterator` 与默认哨兵包装 |
| 首迭代器与结束条件 | 自定义哨兵提供与迭代器的比较 |

哨兵使有限、无限和按需生成的范围使用共同接口。
标准概念要求哨兵能与迭代器比较，不能直接把任意普通谓词当作哨兵。
无限范围必须先截取有限部分，完整遍历才能结束。

`ranges::sort(v)` 不再重复写 `v.begin()` 和 `v.end()`。
范围包装能减少首尾来自不同容器、首尾顺序写反等错误。
手工构造错误子范围仍然不合法，不能任意混合边界。

自己的算法也可接收范围，再委托迭代器算法。
原书的旧 `my_sort` 未给出实现；若补全为 `ranges::sort`，则需要随机访问。
同时必须满足 `sortable<iterator_t<R>>`。

范围按迭代能力分为输入、前向、双向、随机访问和连续范围。
这些能力与相应迭代器概念对应，详见 §14.5。

示例：[14_01_range_sort_subrange_and_counted_iterator.cpp](../examples/14_ranges/14_01_range_sort_subrange_and_counted_iterator.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.1，原书第 185—186 页。
#include <cassert>
import std;

template<std::ranges::random_access_range R>
    requires std::sortable<std::ranges::iterator_t<R>>
void my_sort(R& range)
{
    // 使用 ranges CPO 处理符合要求的异型哨兵，不假定范围有成员 begin/end。
    std::ranges::sort(range);
}

int main()
{
    std::vector<int> values{4, 1, 3, 2};
    my_sort(values);
    assert(std::ranges::is_sorted(values));
    auto first_three = std::ranges::subrange{
        std::counted_iterator{values.begin(), 3}, std::default_sentinel};
    assert(std::ranges::distance(first_three) == 3);
    for (int value : first_three) std::cout << value << '\n';
    auto last_two = std::ranges::subrange{values.begin() + 2, values.end()};
    assert(std::ranges::distance(last_two) == 2);
    std::cout << "last two=" << *last_two.begin() << ' ' << *(last_two.begin() + 1) << '\n';
}
```

实际输出：

```text
1
2
3
last two=3 4
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_01_range_sort_subrange_and_counted_iterator
ctest --test-dir build --output-on-failure -R "^(14_01_range_sort_subrange_and_counted_iterator)$"
```

## 14.2 视图（Views）

原书第 186—188 页；PDF 第 199—201 页。

**原书视图的三个阶段（第 186—187 页）：**以下放在接收 `forward_range auto& r` 的函数中。

```cpp
import std;
using namespace std;
using namespace std::ranges;

void user(forward_range auto& r)
{
    filter_view v{r, [](int x) { return x % 2; }};
    take_view tv{v, 100};
    cout << "odd numbers: ";
    for (int x : tv) cout << x << ' ';
    for (int x : take_view{v, 3}) cout << x << ' ';
    for (int x : take_view{filter_view{r, [](int x) { return x % 2; }}, 3})
        cout << x << ' ';
}
```

原书用以下错误片段说明视图不能引用已销毁的容器；不执行返回后的访问。

```cpp
// 未定义行为：返回视图引用局部 vector，函数返回后再遍历便会悬垂。
auto bad()
{
    vector v = {1, 2, 3, 4};
    return filter_view{v, [](int x) { return x % 2; }};
}
```

第 187—188 页的用户类型原例如下。`Reading` 不是 tuple-like，故原投影不成立。

```cpp
// 编译错误：普通 Reading 没有 elements_view 所需的 tuple/get 接口。
struct Reading {
    int location{};
    int temperature{};
    int humidity{};
    int air_pressure{};
};
struct No_readings {};
int average_temp(vector<Reading> readings)
{
    if (readings.size() == 0) throw No_readings{};
    double s = 0;
    for (int x : views::elements<1>(readings)) s += x;
    return s / readings.size();
}
```

若只修正投影，仍可以保留原返回类型：

```cpp
int average_temp(vector<Reading> readings)
{
    if (readings.empty()) throw No_readings{};
    double s = 0;
    for (int x : readings | views::transform(&Reading::temperature)) s += x;
    return static_cast<int>(s / static_cast<double>(readings.size()));
}
```

转换结果必须可由 int 表示。整数返回会截去小数部分；这是返回类型的行为，并非必然的笔误。
下方 `double average_temperature` 是保留小数的补充接口，不能视为原例的同一返回契约。

视图（view）以另一种方式访问范围。
`filter_view` 跳过不满足谓词的元素。
`take_view` 最多取得指定数量，适合限制较长或无限范围。

可以先给过滤视图命名，再基于它创建并命名截断视图。
也可直接嵌套构造，或通过 §14.4 的管道组合。

视图一般按需计算，不会在创建时就收集全部结果。
原书先限制最多一百项，再演示只取三项。

| 原书视图清单（C++20） | 行为或标准写法 |
|---|---|
| `views::all(r)` | 为整个范围取得适合的视图 |
| `filter_view` | 保留满足谓词的元素 |
| `transform_view` | 对访问到的元素应用转换 |
| `take_view` | 最多取得前 n 个元素 |
| `take_while_view` | 从首部取到首次不满足谓词之前 |
| `drop_view` | 跳过前 n 个元素 |
| `drop_while_view` | 跳过首部连续满足谓词的元素 |
| `join_view` | 把范围中的范围展平 |
| `split_view` | 按元素或范围分隔符拆分为子范围 |
| `common_view` | 适用时把首迭代器和哨兵转换为同型 |
| `reverse_view` | 反向遍历，要求双向范围 |
| `views::elements<N>` | 投影元组类元素的第 N 项，零起始 |
| `keys_view` / `views::keys` | 投影配对的第零项 |
| `values_view` / `views::values` | 投影配对的第一项 |
| `ref_view` | 引用另一个范围，访问其原元素 |

原书 `all_view` 按标准接口改写为 `views::all`。
视图本身也是范围，可传给匹配要求的范围算法。
转换可能返回值或引用，取决于转换函数。

引用视图不拥有底层元素。
过滤视图若引用函数的局部容器，返回后便会悬垂。
即使底层容器仍然存在，修改其结构也可能使视图迭代器失效。

原书将所有视图描述为不拥有元素，这是常见用法的简化。
现行标准也允许拥有元素的 `owning_view`、`single_view` 等。
通过移动临时容器构造的视图可以拥有该容器；view 不保证复制能力。

`view` 对移动和析构有相应的复杂度要求。
可复制视图的复制应为常数复杂度，但视图也可以只支持移动。
按值传视图适合便宜或可移动的视图；不应假定所有视图可复制。

用户类型也能应用过滤和投影。
原书的 `Reading` 保存位置、温度、湿度与气压。
普通结构体不会自动满足元组接口要求。

因此不能直接对普通 `Reading` 使用 `elements<1>`。
这里用 `transform` 投影 `Reading::temperature`。
对真实元组，`elements<1>` 可直接访问第二项。

空读数没有平均值，应在除法前报告错误。
用浮点数累计并返回平均值，可避免原书返回 `int` 时的截断。
本例不通过浮点精确相等的比较检查结果。

示例：[14_02_views_adaptors_and_member_projection.cpp](../examples/14_ranges/14_02_views_adaptors_and_member_projection.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.2，原书第 186—188 页。
#include <cassert>
import std;

struct Reading { int location; int temperature; int humidity; int air_pressure; };
double average_temperature(const std::vector<Reading>& readings)
{
    if (readings.empty()) throw std::invalid_argument{"no readings"};
    double sum = 0;
    // 普通结构体使用成员投影，不能假定满足 tuple 的 get 接口。
    for (int temperature : readings | std::views::transform(&Reading::temperature)) sum += temperature;
    return sum / static_cast<double>(readings.size());
}
template<std::ranges::input_range R>
void print_values(const std::string& label, R&& range)
{
    std::cout << label << ':';
    for (const auto& value : range) std::cout << ' ' << value;
    std::cout << '\n';
}

int main()
{
    std::vector<int> values{1, 2, 3, 4, 5, 6};
    auto odd = [](int value) { return value % 2 != 0; };
    std::ranges::filter_view filtered{values, odd};
    std::ranges::take_view first{filtered, 3};
    print_values("odd", first);
    print_values("all", std::views::all(values));
    print_values("squared", values | std::views::transform([](int value) { return value * value; }));
    print_values("take while", values | std::views::take_while([](int value) { return value < 4; }));
    print_values("drop", values | std::views::drop(3));
    print_values("drop while", values | std::views::drop_while([](int value) { return value < 4; }));
    const std::vector<std::vector<int>> nested{{1, 2}, {3}};
    print_values("joined", nested | std::views::join);
    const std::string text{"red,blue,green"};
    std::cout << "split:";
    for (auto word : text | std::views::split(',')) {
        std::cout << ' ';
        for (char character : word) std::cout << character;
    }
    std::cout << '\n';
    auto counted = std::views::counted(values.begin(), 3);
    print_values("common", counted | std::views::common);
    print_values("reversed", values | std::views::reverse);
    const std::map<std::string, int> table{{"alpha", 10}, {"beta", 20}};
    print_values("keys", table | std::views::keys);
    print_values("values", table | std::views::values);
    const std::vector<std::tuple<int, int>> pairs{{1, 20}, {2, 24}};
    print_values("tuple temperatures", pairs | std::views::elements<1>);
    std::ranges::ref_view referenced{values};
    assert(&*referenced.begin() == &values.front());
    const double average = average_temperature({{1, 20, 50, 1000}, {2, 24, 60, 1001}});
    assert(std::abs(average - 22.0) < 0.001);
    std::cout << "average=" << average << '\n';
    bool caught = false;
    try { static_cast<void>(average_temperature({})); }
    catch (const std::invalid_argument&) { caught = true; }
    assert(caught);
}
```

实际输出：

```text
odd: 1 3 5
all: 1 2 3 4 5 6
squared: 1 4 9 16 25 36
take while: 1 2 3
drop: 4 5 6
drop while: 4 5 6
joined: 1 2 3
split: red blue green
common: 1 2 3
reversed: 6 5 4 3 2 1
keys: alpha beta
values: 10 20
tuple temperatures: 20 24
average=22
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_02_views_adaptors_and_member_projection
ctest --test-dir build --output-on-failure -R "^(14_02_views_adaptors_and_member_projection)$"
```

## 14.3 范围工厂（Generators）

原书第 188—188 页；PDF 第 201—201 页。

**原书输入流的两种独立用法（第 188 页）：**原输入来自 cin。
第一种逐个输出，第二种将新读入的复数平方；它们分别消费各自的输入。

```cpp
import std;
using namespace std;
using namespace std::ranges;
void echo_complex()
{
    for (auto x : istream_view<complex<double>>(cin)) cout << x << '\n';
}
void square_complex()
{
    auto cplx = istream_view<complex<double>>(cin);
    for (auto x : transform_view(cplx, [](auto z) { return z * z; })) cout << x << '\n';
}
```

下方用 istringstream 固定输入 `1 2 3`，便于重复验证。
数值平方为 `1 4 9`，实际 complex 流显示同时带有零虚部。

本节的生成器（generator）指范围工厂。
它们按需提供元素，不要求先填入容器。
这里讨论 `iota_view` 等，不是 C++23 协程类型 `std::generator`。

| 范围工厂（C++20） | 结果 |
|---|---|
| `empty_view<T>` / `views::empty<T>` | 类型为 T 的空范围 |
| `single_view{x}` / `views::single(x)` | 只有 x 的范围 |
| `iota_view{x}` / `views::iota(x)` | 从 x 起用 `++` 不断递增 |
| `iota_view{x,y}` / `views::iota(x,y)` | 从 x 到 y 之前的范围 |
| `istream_view<T>{is}` / `views::istream<T>(is)` | 通过 `>>` 从输入流提取 T |

有界 `iota` 不包含终点。
边界必须可到达；有符号数不能无限递增到溢出。
无限遍历无法完成，应使用 `take` 等限制元素数量。

`istream_view` 是单遍输入视图。
读取会推进输入流，不能假定再次遍历还能得到同样的输入。
流对象必须仍然存在。

原书从流中读取复数，再把每个复数平方。
输入 `1 2 3` 的平方数值为 `1 4 9`。
复数的流输出使用复数格式，同时显示实部和虚部。

示例：[14_03_range_factories_iota_and_stream_values.cpp](../examples/14_ranges/14_03_range_factories_iota_and_stream_values.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.3，原书第 188—188 页。
#include <cassert>
import std;

int main()
{
    const auto empty = std::views::empty<int>;
    auto single = std::views::single(7);
    assert(empty.empty() && single.size() == 1 && *single.begin() == 7);
    std::cout << "single=" << *single.begin() << '\n';
    std::cout << "bounded:";
    for (int value : std::views::iota(42, 52)) std::cout << ' ' << value;
    std::cout << '\n';
    std::cout << "unbounded taken:";
    // 先截断再遍历，不让有符号递增接近溢出。
    for (int value : std::views::iota(42) | std::views::take(3)) std::cout << ' ' << value;
    std::cout << '\n';
    std::istringstream input{"1 2 3"};
    auto complex_values = std::views::istream<std::complex<double>>(input);
    static_assert(std::ranges::input_range<decltype(complex_values)>);
    static_assert(!std::ranges::forward_range<decltype(complex_values)>);
    for (auto value : complex_values | std::views::transform([](auto number) { return number * number; }))
        std::cout << value << '\n';
    assert(input.eof());
}
```

实际输出：

```text
single=7
bounded: 42 43 44 45 46 47 48 49 50 51
unbounded taken: 42 43 44
(1,0)
(4,0)
(9,0)
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_03_range_factories_iota_and_stream_values
ctest --test-dir build --output-on-failure -R "^(14_03_range_factories_iota_and_stream_values)$"
```

## 14.4 管道（Pipelines）

原书第 188—190 页；PDF 第 201—203 页。

范围适配器函数构造视图，并可通过 `|` 组合。
`r | views::filter(odd) | views::take(3)` 先过滤，再取前三项。
这一写法对应嵌套视图，并按从左到右的顺序呈现处理步骤。

初始对象可以是容器范围，也可以是范围工厂的结果。
`r|f|g` 相当于先对 r 应用适配器 f，再对结果应用适配器 g。
不要求先生成完整的中间容器。

适配器位于 `std::ranges::views`。
`std::views` 是其别名，使用 `views::` 可清楚表示范围操作。
局部引入名字可以缩短代码，但应控制命名冲突。

对输入 `1 2 3 4 5 6 7 8 0`，示例结果为 `1 3 5`。
手写循环也能完成过滤和计数，但需要自行处理这两个条件。
本例比较两种写法的结果，不假定管道总比循环快。

视图与管道通过模板实现，具体性能仍须测量。
若实现不能满足需求，可用传统循环保持相同语义。
避免在惰性转换函数中依赖可变副作用和特定调用次数。

**C++23 补充：**
`views::zip` 配对多个范围，到最短范围的末尾为止。

`ranges::to` 把结果物化成拥有元素的容器。
这两个接口不属于原书本节的 C++20 清单。

示例：[14_04_lazy_filter_take_pipeline_and_loop.cpp](../examples/14_ranges/14_04_lazy_filter_take_pipeline_and_loop.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.4，原书第 188—190 页。
#include <cassert>
import std;

int main()
{
    const std::vector<int> input{1, 2, 3, 4, 5, 6, 7, 8, 0};
    auto odd = [](int value) { return value % 2 != 0; };
    auto pipeline = input | std::views::filter(odd) | std::views::take(3);
    std::vector<int> selected;
    for (int value : pipeline) selected.push_back(value);
    std::vector<int> conventional;
    for (int value : input) {
        if (!odd(value)) continue;
        conventional.push_back(value);
        if (conventional.size() == 3) break;
    }
    assert(selected == conventional && selected == std::vector<int>({1, 3, 5}));
    for (std::size_t index = 0; index < selected.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << selected[index];
    std::cout << "\npipeline agrees with loop\n";
}
```

实际输出：

```text
1 3 5
pipeline agrees with loop
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_04_lazy_filter_take_pipeline_and_loop
ctest --test-dir build --output-on-failure -R "^(14_04_lazy_filter_take_pipeline_and_loop)$"
```

补充示例：

补充示例使用 C++23 标准接口。
`zip` 引用原范围的元素，因此源范围须保持有效。
`to<vector>` 复制转换结果，使结果容器拥有自己的元素。

示例：[14_04_cpp23_zip_and_range_materialization.cpp](../examples/14_ranges/14_04_cpp23_zip_and_range_materialization.cpp)。完整模块补充：C++23；不含模块导入：C++23。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23。
// 对应《A Tour of C++》第三版 §14.4，原书第 188—190 页。
#include <cassert>
import std;

int main()
{
    std::vector<std::string> names{"alpha", "beta", "gamma"};
    std::vector<int> numbers{10, 20};
    auto paired = std::views::zip(names, numbers);
    assert(paired.size() == 2);
    for (auto [name, number] : paired)
        std::cout << name << ": " << number << '\n';
    auto selected = numbers | std::views::transform([](int value) { return value + 1; })
                            | std::ranges::to<std::vector>();
    // 结果已拥有元素；随后修改源数组不影响已物化的结果。
    numbers[0] = 99;
    assert(selected == std::vector<int>({11, 21}));
    std::cout << "owned:";
    for (int value : selected) std::cout << ' ' << value;
    std::cout << '\n';
    auto owned = std::views::all(std::vector<int>{1, 2, 3});
    static_assert(std::ranges::view<decltype(owned)>);
    std::cout << "owning view size=" << owned.size() << '\n';
}
```

实际输出：

```text
alpha: 10
beta: 20
owned: 11 21
owning view size=3
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_04_cpp23_zip_and_range_materialization
ctest --test-dir build --output-on-failure -R "^(14_04_cpp23_zip_and_range_materialization)$"
```

## 14.5 概念概览（Concepts Overview）

原书第 190—190 页；PDF 第 203—203 页。

标准库概念分为三类：类型属性、迭代器能力和范围能力。
这些概念让模板能在声明处明确接口要求。
标准概念能减少重复定义，并保持通用代码的术语一致。

`static_assert` 可检查一个实例的编译期概念结果。
但它不能证明严格弱序、相等保持等全部语义规律。
这些语义仍由类型和操作的实现者保证。

示例：[14_05_standard_concepts_constrain_range_operations.cpp](../examples/14_ranges/14_05_standard_concepts_constrain_range_operations.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5，原书第 190—190 页。
#include <cassert>
import std;

template<std::ranges::input_range R>
    requires std::integral<std::ranges::range_value_t<R>>
long sum_values(R&& range)
{
    long sum = 0;
    for (auto value : range) sum += value;
    return sum;
}

int main()
{
    std::vector<int> values{1, 2, 3};
    static_assert(std::regular<int>);
    static_assert(std::contiguous_iterator<decltype(values.begin())>);
    static_assert(std::ranges::contiguous_range<decltype(values)>);
    // 三类概念分别约束元素类型、访问位置和完整输入范围。
    const auto sum = sum_values(values);
    assert(sum == 6);
    std::cout << "sum=" << sum << '\n';
}
```

实际输出：

```text
sum=6
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_05_standard_concepts_constrain_range_operations
ctest --test-dir build --output-on-failure -R "^(14_05_standard_concepts_constrain_range_operations)$"
```

### 14.5.1 类型概念（Type Concepts）

原书第 190—192 页；PDF 第 203—205 页。

**原书公共类型片段（第 190 页）：**`some_fct` 等是未给出实现的函数。

```cpp
// 编译错误：common_type 是 traits 结构体，原代码遗漏 _t，并遗漏首行分号。
common_type<string, const char*> s1 = some_fct()
common_type<string, const char*> s2 = some_other_fct();
```

```cpp
// 编译错误：不能用 using 声明特化 common_type_t 别名模板。
using common_type_t<Bigint, long> = Bigint;
```

下方完整补全使用 `common_type_t` 作为结果类型，并特化 `common_type` 结构体。
`BigInt` 中的 long 只承载示例值，不实现任意精度整数。

类型概念描述属性和类型之间的关系。
使用标准概念可以简化许多模板约束。
下面保留原书各组清单，并使用现行标准名字和条件。

| 核心类型概念 `<concepts>` | 要求概要 |
|---|---|
| `same_as<T,U>` | 两个类型相同，关系对称 |
| `derived_from<T,U>` | T/U 均为类；T 为 U 本身或 U 的公开无歧义派生类 |
| `convertible_to<T,U>` | 可隐式及显式转换，结果满足一致性语义 |
| `common_reference_with<T,U>` | 共享一致的公共引用类型 |
| `common_with<T,U>` | 共享一致的公共类型及相关引用关系 |
| `integral<T>` | 整数类型，包含 bool |
| `signed_integral<T>` | 有符号整数类型 |
| `unsigned_integral<T>` | 无符号整数类型，包含 bool |
| `floating_point<T>` | 浮点类型 |
| `assignable_from<T,U>` | 左值引用 T 可接受 U 赋值，并满足相关引用关系 |
| `swappable_with<T,U>` | 两方向交换及自身交换有效，满足公共引用要求 |
| `swappable<T>` | T 左值可由 `ranges::swap` 交换 |

混合 `int` 与 `double` 等类型时，可用公共类型进行操作。
`common_with` 描述可用的类型关系，不保证数学上无损。
转换到公共类型仍可能存在范围或精度损失。

实际结果类型写作 `common_type_t<T,U>`。
`common_type<T,U>` 本身是类型特征结构体，不是结果类型。
如需支持用户类型，可合法特化 `std::common_type`。

不能特化别名模板 `common_type_t`。
示例为 `BigInt` 与 `long` 提供双向公共类型。
实际大整数库必须另行处理溢出；此类型只演示公共类型机制。

| 比较概念 `<concepts>` / `<compare>` | 要求概要 |
|---|---|
| `equality_comparable_with<T,U>` | 两类型可相等比较，关系和公共引用一致 |
| `equality_comparable<T>` | 类型自身满足相等比较 |
| `totally_ordered_with<T,U>` | 混合比较满足一致的全序语义 |
| `totally_ordered<T>` | 类型自身满足相等与关系比较 |
| `three_way_comparable_with<T,U>` | 混合三路比较与对应公共引用关系一致 |
| `three_way_comparable<T>` | 类型自身满足三路比较要求 |

目前不能通过不同参数列表重载同名概念。
所以库分别提供单类型和 `_with` 两类名字。

概念表达式为真不能自动验证所有运行期值上的全序规律。
原书注明比较概念受 Stepanov（2009）的泛型编程研究影响。

原书还给出自定义 `Boolean` 概念。
它要求接受 true、false、相等比较、取反和赋值表达式。
标准没有名为 `boolean` 的公开概念；Boolean 不是标准概念。

| 对象概念 `<concepts>` | 要求概要 |
|---|---|
| `destructible<T>` | 满足不抛异常的可析构性 |
| `constructible_from<T,Args...>` | 可析构且能由参数构造 |
| `default_initializable<T>` | 满足默认、值和列表初始化的相关形式 |
| `move_constructible<T>` | 可从同类型右值构造与转换 |
| `copy_constructible<T>` | 支持规定的复制及移动构造形式 |
| `movable<T>` | 对象类型，可移动构造、赋值、交换 |
| `copyable<T>` | 可移动且满足复制构造与多种复制赋值 |
| `semiregular<T>` | 可复制且可默认初始化 |
| `regular<T>` | 半正则且满足相等比较 |

正则类型（regular type）按值构造、复制和比较的语义接近整数。
这使通用代码的行为更容易分析。

类未定义相等比较时，可能只满足半正则要求。
不能把每个具有默认构造函数的类都当成正则类型。

| 可调用概念 `<concepts>` | 要求概要 |
|---|---|
| `invocable<F,Args...>` | 可通过 `std::invoke` 调用 |
| `regular_invocable<F,Args...>` | 另要求相等保持，不修改函数对象或实参 |
| `predicate<F,Args...>` | 正则可调用，结果满足布尔测试要求 |
| `relation<F,T,U>` | 对 T/T、U/U、T/U、U/T 均为谓词 |
| `equivalence_relation<F,T,U>` | 关系还满足自反、对称、传递 |
| `strict_weak_order<F,T,U>` | 关系还满足严格弱序 |

相等保持要求相等输入产生相等输出，并满足稳定性条件。
`invocable` 与 `regular_invocable` 的差别包括语义要求。
编译器不能仅靠概念表达式证明这些性质。

等价关系是自反、对称和传递的关系。
严格弱序要求非自反、传递，以及不可比较关系的传递。
它还意味着非对称：若 `comp(a,b)` 真，则反向必为假。

排序中的等价是 `!comp(a,b) && !comp(b,a)`。
这种等价关系不必与对象的 `==` 一致。
把 `<=` 用作排序比较器会违反非自反要求，因此不能用于排序。

示例：[14_05_01_type_common_comparison_and_callable_concepts.cpp](../examples/14_ranges/14_05_01_type_common_comparison_and_callable_concepts.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5.1，原书第 190—192 页。
#include <cassert>
import std;

struct BigInt {
    long value;
    BigInt(long number = 0) : value{number} {}
    auto operator<=>(const BigInt&) const = default;
};
namespace std {
template<> struct common_type<BigInt, long> { using type = BigInt; };
template<> struct common_type<long, BigInt> { using type = BigInt; };
}
template<class B>
concept Boolean = requires(B left, B right) {
    left = true; left = false; left = (left == right);
    left = (left != right); left = !left; left = (left = right);
};

int main()
{
    static_assert(std::common_with<int, double>);
    static_assert(std::same_as<std::common_type_t<int, double>, double>);
    static_assert(std::common_with<BigInt, long>);
    static_assert(std::regular<BigInt> && std::three_way_comparable<BigInt>);
    static_assert(Boolean<bool>);
    const std::common_type_t<std::string, const char*> first{"alpha"}, second{"beta"};
    assert(first < second);
    std::common_type_t<BigInt, long> value{42L};
    std::cout << "common value=" << value.value << '\n';
    auto parity_equal = [](int left, int right) { return left % 2 == right % 2; };
    auto by_parity = [](int left, int right) { return left % 2 < right % 2; };
    static_assert(std::equivalence_relation<decltype(parity_equal), int, int>);
    static_assert(std::strict_weak_order<decltype(by_parity), int, int>);
    // 概念表达式只检查调用形式；此处另行检查一组实际语义关系。
    assert(parity_equal(1, 3) && !by_parity(1, 3) && !by_parity(3, 1));
    assert(1 != 3 && !by_parity(2, 2));
    std::cout << "comparator equivalent=" << std::boolalpha
              << (!by_parity(1, 3) && !by_parity(3, 1)) << " equality=" << (1 == 3) << '\n';
}
```

实际输出：

```text
common value=42
comparator equivalent=true equality=false
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_05_01_type_common_comparison_and_callable_concepts
ctest --test-dir build --output-on-failure -R "^(14_05_01_type_common_comparison_and_callable_concepts)$"
```

### 14.5.2 迭代器概念（Iterator Concepts）

原书第 192—193 页；PDF 第 205—206 页。

**原书哨兵（第 193 页）：**在此例中，文本确实包含换行符，扫描可在有效字符处停止。

```cpp
import std;
using namespace std;

template<class Iter>
class Sentinel {
public:
    Sentinel(int ee) : end(ee) {}
    Sentinel() : end(0) {}
    friend bool operator==(const Iter& p, Sentinel s) { return *p == s.end; }
    friend bool operator!=(const Iter& p, Sentinel s) { return !(p == s); }
private:
    iter_value_t<const char*> end;
};
static_assert(sentinel_for<Sentinel<const char*>, const char*>);

void user()
{
    const char aa[] = "Hello, World!\nBye for now\n";
    ranges::for_each(aa, Sentinel<const char*>('\n'), [](const char x) { cout << x; });
}
```

它写出 `Hello, World!`，不追加换行，不写 `Bye for now`。
没有停止字符时不能继续这样扫描；下方另给带物理末尾的补充哨兵。

迭代器概念用于区分算法所需的访问能力。
实现可据此选择适合输入的算法版本。
原书清单简化了部分参数和语义，下表列出现行标准形式。

| 迭代器概念 `<iterator>` | 要求概要 |
|---|---|
| `input_or_output_iterator<I>` | 可递增、可解引用，并满足差值类型要求 |
| `sentinel_for<S,I>` | S 半正则，可与 I 比较，表示有效结束位置 |
| `sized_sentinel_for<S,I>` | 两方向相减得到正确距离，距离计算为常数时间 |
| `input_iterator<I>` | 可间接读取，支持单遍输入 |
| `output_iterator<I,T>` | 可间接写入 T；必须给出写入类型 |
| `forward_iterator<I>` | 输入迭代器，支持多遍与同型位置比较 |
| `bidirectional_iterator<I>` | 前向迭代器，另支持递减 |
| `random_access_iterator<I>` | 双向迭代器，支持常数时间位置算术及下标 |
| `contiguous_iterator<I>` | 随机访问且地址与连续元素位置一致 |
| `permutable<I>` | 前向访问，并支持规定的间接移动和交换 |
| `mergeable<I1,I2,Out,Comp>` | 输入可按比较关系合并，并复制到输出 |
| `sortable<I,Comp>` | 可置换，且比较关系满足间接严格弱序要求 |

输入迭代器可读取，不意味着一定禁止写入。
输出迭代器可写入，也不意味着一定禁止读取。
随机访问、连续等概念描述能力，不规定具体内部表示。

`sortable<I>` 本身只要求前向迭代能力。
`ranges::sort` 还要求随机访问；因此链表不适用该算法。
算法约束须以实际调用接口为准。

哨兵把结束条件包装为可以与迭代器比较的对象。
原书的哨兵在遇到指定字符时停止遍历，用于输出换行前的文本。
默认构造满足 `sentinel_for` 对半正则状态的要求。

若哨兵只检查 `*p`，输入必须确实包含该停止字符。
否则扫描会越过可访问存储，触发未定义行为。
本例另保存物理末尾，先检查边界，再读字符。

结束条件可以是字符匹配或到达物理末尾。
`operator==` 是结束测试；C++20 可重写反向比较和 `!=`。
比较确认已到达终点后，不能继续推进或解引用终点。

本例不输出内嵌换行之后的 `Bye for now`。
没有分隔符的有界输入也能正常停止。

原书用 for_each 直接输出字符，且不追加换行。
本例先用 copy 将字符复制到字符串并检查结果，再为显示结果追加换行。

示例：[14_05_02_bounded_sentinel_and_iterator_requirements.cpp](../examples/14_ranges/14_05_02_bounded_sentinel_and_iterator_requirements.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5.2，原书第 192—193 页。
#include <cassert>
import std;

struct Sentinel {
    const char* physical_end{};
    char stop{};
    friend bool operator==(const char* position, Sentinel sentinel)
    {
        // 先检查物理边界，只有仍在范围内才读取字符。
        return position == sentinel.physical_end || *position == sentinel.stop;
    }
};
static_assert(std::sentinel_for<Sentinel, const char*>);
static_assert(!std::sized_sentinel_for<Sentinel, const char*>);
static_assert(std::contiguous_iterator<const char*>);
static_assert(std::output_iterator<int*, int>);

int main()
{
    const char message[]{"Hello, World!\nBye for now\n"};
    const char* first = message;
    const char* last = message + sizeof(message) - 1;
    std::string output;
    std::ranges::copy(first, Sentinel{last, '\n'}, std::back_inserter(output));
    assert(output == "Hello, World!");
    std::cout << output << '\n';
    const char no_delimiter[]{"bounded"};
    const char* start = no_delimiter;
    const char* finish = no_delimiter + sizeof(no_delimiter) - 1;
    std::string bounded;
    std::ranges::copy(start, Sentinel{finish, '\n'}, std::back_inserter(bounded));
    assert(bounded == "bounded");
    std::cout << bounded << '\n';
}
```

实际输出：

```text
Hello, World!
bounded
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_05_02_bounded_sentinel_and_iterator_requirements
ctest --test-dir build --output-on-failure -R "^(14_05_02_bounded_sentinel_and_iterator_requirements)$"
```

### 14.5.3 范围概念（Range Concepts）

原书第 193—194 页；PDF 第 206—207 页。

范围概念把迭代能力提升为整个范围的属性。
可以根据这些概念提供重载，让算法按输入能力选择实现。

| 范围概念 `<ranges>` | 要求概要 |
|---|---|
| `range<R>` | 有首迭代器及结束哨兵 |
| `sized_range<R>` | 可在摊还常数时间取得尺寸 |
| `view<R>` | range、movable、enable_view，并满足视图复杂度语义 |
| `common_range<R>` | 首迭代器与哨兵类型相同 |
| `input_range<R>` | 迭代器满足输入迭代器 |
| `output_range<R,T>` | 可向迭代器写入 T，须给出 T |
| `forward_range<R>` | 迭代器支持多遍向前遍历 |
| `bidirectional_range<R>` | 迭代器还支持向后遍历 |
| `random_access_range<R>` | 迭代器支持常数时间随机访问 |
| `contiguous_range<R>` | 连续迭代器与 data 所指元素地址一致 |

`common_range` 只表示首尾类型一致，不表示公共元素类型。
`view` 不要求可复制，也不等同于不拥有元素。
`sized_range` 并非仅检查有没有名为 size 的成员函数。

本例为随机访问与一般输入范围提供不同实现。
随机访问路径可按位置前进；输入路径使用递增。
两条路径执行同样的求和操作，输出显示所选的能力类别。

`filter` 后常会失去尺寸或随机访问能力。
`istream_view` 是单遍输入范围。
不能仅凭底层容器的能力，推断组合后的视图仍保留全部能力。

示例：[14_05_03_range_categories_views_and_overload_selection.cpp](../examples/14_ranges/14_05_03_range_categories_views_and_overload_selection.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5.3，原书第 193—194 页。
#include <cassert>
import std;

template<std::ranges::input_range R>
long sum_range(R&& range)
{
    std::cout << "input path\n";
    long sum = 0;
    for (auto value : range) sum += value;
    return sum;
}
template<std::ranges::random_access_range R>
long sum_range(R&& range)
{
    std::cout << "random access path\n";
    long sum = 0;
    auto position = std::ranges::begin(range);
    const auto count = std::ranges::distance(range);
    for (std::ranges::range_difference_t<R> index = 0; index < count; ++index) sum += position[index];
    return sum;
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<int> list{1, 2, 3};
    static_assert(std::ranges::contiguous_range<decltype(vector)>);
    static_assert(std::ranges::common_range<decltype(list)>);
    static_assert(std::ranges::output_range<decltype(vector), int>);
    const auto first = sum_range(vector);
    const auto second = sum_range(list);
    assert(first == 6 && second == 6);
    auto odd = vector | std::views::filter([](int value) { return value % 2 != 0; });
    static_assert(std::ranges::view<decltype(odd)>);
    static_assert(!std::ranges::random_access_range<decltype(odd)>);
    static_assert(!std::ranges::sized_range<decltype(odd)>);
    const auto selected = sum_range(odd);
    assert(selected == 4);
    std::cout << "sums=" << first << ' ' << second << ' ' << selected << '\n';
}
```

实际输出：

```text
random access path
input path
input path
sums=6 6 4
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_05_03_range_categories_views_and_overload_selection
ctest --test-dir build --output-on-failure -R "^(14_05_03_range_categories_views_and_overload_selection)$"
```

## 14.6 建议（Advice）

原书第 194—194 页；PDF 第 207—207 页。

1. 迭代器对写法繁琐时，使用范围算法。
2. 使用范围算法时，显式限定或引入其名字。
3. 范围处理管道可由视图、范围工厂和适配器组成。
4. 用谓词式结束条件时，定义可比较的哨兵类型。
5. 使用 static_assert 检查具体类型的概念表达式。
6. 缺少需要的范围算法时，可写匹配实际调用约束的包装。
7. 按值使用的类型，理想情况下应满足 regular。
8. 适用时优先使用标准库概念。
9. 请求并行执行时，避免数据竞争和死锁。

示例：[14_06_constrained_pipeline_and_finite_generation.cpp](../examples/14_ranges/14_06_constrained_pipeline_and_finite_generation.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.6，原书第 194—194 页。
#include <cassert>
import std;

int main()
{
    auto finite = std::views::iota(1) | std::views::filter([](int value) { return value % 2 != 0; })
                                    | std::views::take(3);
    static_assert(std::ranges::view<decltype(finite)>);
    static_assert(std::ranges::input_range<decltype(finite)>);
    // 无限工厂先取有限前缀，再交给算法完整遍历。
    int sum = 0;
    std::ranges::for_each(finite, [&sum](int value) {
        sum += value;
        std::cout << value << '\n';
    });
    assert(sum == 9);
    std::cout << "sum=" << sum << '\n';
}
```

实际输出：

```text
1
3
5
sum=9
```

运行方式（从本目录根部执行）：

```bash
cmake -B build
cmake --build build --target 14_06_constrained_pipeline_and_finite_generation
ctest --test-dir build --output-on-failure -R "^(14_06_constrained_pipeline_and_finite_generation)$"
```
