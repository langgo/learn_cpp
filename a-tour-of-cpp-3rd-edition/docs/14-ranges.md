# 第 14 章 范围（Ranges）

> 原书题辞：The strongest arguments prove nothing so long as the conclusions are not verified by experience. — Roger Bacon

来源：*A Tour of C++* 第三版，2022 年出版，2023 年版权。

本章对应原书第 185—194 页；PDF 第 198—207 页。

正文保留原书 C++20 主线；后续补充明确标记版本。
完整示例保留 import std，按 C++23 标准库模块编译运行。宏仍用对应头文件；头文件兼容方式需要在构建配置中另行开启。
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

这个包装能接收哪些范围，要看里面调用的旧 my_sort 有什么要求。
原书没有给出旧实现。如果它调用标准 sort，范围就必须能随机访问，只有 forward_range 不够。
下方完整例按这个条件调用 ranges::sort；它还能通过标准定制点对象（CPO）取得非成员 begin/end。

传统算法通常让调用者传 begin/end；范围算法可以直接接收一个容器或其他范围对象。
范围版本位于 std::ranges，并用概念在编译时检查参数能否支持需要的操作。
相关范围工具由 `<ranges>` 提供，排序仍需 `<algorithm>`。

遍历数据需要知道从哪里开始、什么时候结束，这一整段叫范围（range）。
开始位置用迭代器，结束条件用哨兵（sentinel）。哨兵可以是尾迭代器，也可以是不同类型的对象。
常见写法有三种。

| 表示 | 含义与实现方式 |
|---|---|
| 首迭代器与尾迭代器 | 传统半开区间，可用 `subrange` 包装 |
| 首迭代器与数量 | 用 `counted_iterator` 与默认哨兵包装 |
| 首迭代器与结束条件 | 自定义哨兵提供与迭代器的比较 |

有哨兵以后，已经存好的数据和逐项生成的数据都可以用同样的方式判断结束。
但哨兵要能与迭代器比较，不能随便把一个返回 bool 的函数直接传作哨兵。
没有上界的范围要先加限制，完整遍历才有机会结束；使用整数递增还不能走到溢出。

写 ranges::sort(v)，就不用再重复写 v.begin() 和 v.end()。
这样不容易把起点和终点从两个不同容器里拿错，也不容易写反。
自己创建 subrange 时仍要给对边界，不能随意拼接两个位置。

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

// 函数会重新排列 range；迭代器要能随机访问，元素要满足排序要求，首尾类型可以不同。
template<std::ranges::random_access_range R>
    requires std::sortable<std::ranges::iterator_t<R>>
void my_sort(R& range)
{
    // ranges::sort 会取得合适的 begin/end；不要求它们是成员函数，末尾哨兵也可以是不同类型。
    std::ranges::sort(range);
}

int main()
{
    std::vector<int> values{4, 1, 3, 2};
    my_sort(values);

    assert(std::ranges::is_sorted(values));

    // 这里取三项，原范围必须至少还有三项；计数结束条件不会另外检查 vector 有没有足够元素。
    auto first_three = std::ranges::subrange{
        std::counted_iterator{values.begin(), 3}, std::default_sentinel};
    assert(std::ranges::distance(first_three) == 3);

    for (int value : first_three) std::cout << value << '\n';

    // 两个子范围都使用 values 的原元素；values 销毁或这些位置失效后，不能再遍历子范围。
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
// 未定义行为：视图使用局部 vector 的数据，函数返回时 vector 已销毁，再遍历会访问不存在的数据。
auto bad()
{
    vector v = {1, 2, 3, 4};
    return filter_view{v, [](int x) { return x % 2; }};
}
```

第 187—188 页的用户类型原例如下。`Reading` 不是 tuple-like，故原投影不成立。

```cpp
// 编译错误：Reading 是普通结构体，没有 elements_view 要求的 tuple/get 接口。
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

转换前的结果必须在 int 的范围内。返回 int 会丢掉小数部分，这是返回类型带来的效果，不一定是原书笔误。
下方 double average_temperature 会保留小数，是另一个补充接口；不能说它与原来的 int 接口返回结果相同。

想只读奇数，可以给原范围加 filter_view；想只读前几项，再加 take_view。
它们改变怎么访问数据，这类范围叫视图（view）。
filter_view 跳过不符合条件的值，take_view 最多产出指定数量。

可以先保存 filter_view，再用它创建 take_view。
也可以把构造写在一起，或用 §14.4 的 | 管道按处理顺序连接。

通常创建视图时还没有筛出所有结果，开始遍历时才逐项检查或计算，这叫按需计算。
原书先写最多取一百项，再演示只取三项。

| 原书视图清单（C++20） | 行为或标准写法 |
|---|---|
| `views::all(r)` | 为整个范围取得适合的视图 |
| `filter_view` | 保留满足谓词的元素 |
| `transform_view` | 对访问到的元素应用转换 |
| `take_view` | 最多取得前 n 个元素 |
| `take_while_view` | 从首部取到首次不满足谓词之前 |
| `drop_view` | 跳过前 n 个元素 |
| `drop_while_view` | 跳过首部连续满足谓词的元素 |
| `join_view` | 逐个读取内层范围，连成一串元素 |
| `split_view` | 按元素或范围分隔符拆分为子范围 |
| `common_view` | 适用时把 begin/end 转成同一种类型 |
| `reverse_view` | 反向遍历，要求双向范围 |
| `views::elements<N>` | 只读取 tuple 类元素的第 N 项，从 0 编号 |
| `keys_view` / `views::keys` | 投影配对的第零项 |
| `values_view` / `views::values` | 投影配对的第一项 |
| `ref_view` | 读取另一范围的原元素，不负责保存或释放 |

原书 `all_view` 按标准接口改写为 `views::all`。
视图本身也是范围，可传给匹配要求的范围算法。
转换可能返回值或引用，取决于转换函数。

引用视图使用已有元素，不负责保存或释放它们。使用时原数据必须还在。
如果返回一个引用局部 vector 的视图，函数结束时 vector 已经销毁，再遍历就会用到不存在的数据，这叫悬垂。
即使 vector 还在，扩容、插入或删除也可能让保存的位置失效。

原书按常见用法，把视图都说成不拥有元素。这个说法作了简化。
现行标准里 owning_view 可以负责保存一个容器，single_view 自己保存一个值。
把临时容器移动进视图，数据就由视图管理；但这个视图不一定支持复制。

标准对 view 的移动和析构工作量有相应要求。
如果支持复制，复制要是常数复杂度；也允许视图只能移动、不能复制。
按值传视图前要看它是否可复制或可移动，不能直接假定所有视图都能复制。

自定义类型也能筛选，或者只取一个字段，这个取字段操作叫投影。
原书 Reading 记录位置、温度、湿度和气压，但它只是普通结构体，不会自动变成 tuple。

因此不能直接对普通 `Reading` 使用 `elements<1>`。
这里用 `transform` 投影 `Reading::temperature`。
对真实元组，`elements<1>` 可直接访问第二项。

没有读数就不能算平均值，应先报错，避免除以零。
补充例用浮点数累加并返回 double，保留 int 返回会丢掉的小数。
检查结果时允许很小的误差，不要求浮点数精确相等。

示例：[14_02_views_adaptors_and_member_projection.cpp](../examples/14_ranges/14_02_views_adaptors_and_member_projection.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.2，原书第 186—188 页。
#include <cassert>

import std;

struct Reading { int location; int temperature; int humidity; int air_pressure; };

// 读取每条温度并返回平均值，不修改 readings；没有读数时抛出 invalid_argument，避免除以零。
double average_temperature(const std::vector<Reading>& readings)
{
    if (readings.empty()) throw std::invalid_argument{"no readings"};
    double sum = 0;

    // Reading 不是 tuple；通过成员指针取 temperature，不能直接用 elements<1>。
    for (int temperature : readings | std::views::transform(&Reading::temperature)) sum += temperature;
    return sum / static_cast<double>(readings.size());
}

// 打印 label 后遍历一遍；每个元素都要能用 cout 输出。输入流中的值读过以后就被消耗了。
// 函数不会保存传入的范围；打印期间原数据必须还在，访问位置也不能失效。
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

    // filtered 和 first 直接读取 values；使用它们时 values 仍在，且没有插删元素。
    std::ranges::filter_view filtered{values, odd};
    std::ranges::take_view first{filtered, 3};
    print_values("odd", first);
    print_values("all", std::views::all(values));
    print_values("squared", values | std::views::transform([](int value) { return value * value; }));

    // 遇到 4 就停止，不会跳过 4 后再检查 5、6。
    print_values("take while", values | std::views::take_while([](int value) { return value < 4; }));
    print_values("drop", values | std::views::drop(3));
    print_values("drop while", values | std::views::drop_while([](int value) { return value < 4; }));
    const std::vector<std::vector<int>> nested{{1, 2}, {3}};
    print_values("joined", nested | std::views::join);
    const std::string text{"red,blue,green"};

    std::cout << "split:";

    // word 访问的是 text 中的一段字符，不是新建的 string；使用 word 时 text 必须还在。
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

    // ref_view 使用 values 的现有元素，不负责释放；视图还在不代表 values 也一定还在。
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

不想先把值全部存进容器，也可以边遍历边产生值。创建这类范围的接口叫范围工厂，本节也沿用原书叫生成器（generator）。
这里是 iota_view 等接口，不是 C++23 的协程类型 std::generator。

| 范围工厂（C++20） | 结果 |
|---|---|
| `empty_view<T>` / `views::empty<T>` | 类型为 T 的空范围 |
| `single_view{x}` / `views::single(x)` | 只有 x 的范围 |
| `iota_view{x}` / `views::iota(x)` | 从 x 起用 `++` 不断递增 |
| `iota_view{x,y}` / `views::iota(x,y)` | 从 x 到 y 之前的范围 |
| `istream_view<T>{is}` / `views::istream<T>(is)` | 通过 `>>` 从输入流提取 T |

iota(x,y) 在到达 y 之前停止，不输出 y；从 x 递增时必须能到达 y。
iota(x) 没有上界，直接走完整个范围不会结束；对有符号整数，还不能一直递增到溢出。
需要完整遍历时，先用 take 等接口限制数量，并保证寻找结果时也不会越过数值边界。

istream_view 每前进一步就从流里读出新值，读过的数据不会自动恢复，所以是单遍输入视图。
再次遍历不保证重读同一批数据。整个读取期间，输入流对象必须还在。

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

    // 遇到上界 52 前就结束，所以只输出 42 到 51。
    for (int value : std::views::iota(42, 52)) std::cout << ' ' << value;

    std::cout << '\n';
    std::cout << "unbounded taken:";

    // 用 take(3) 只取三项；不会让这个 int 序列一直递增到溢出。
    for (int value : std::views::iota(42) | std::views::take(3)) std::cout << ' ' << value;

    std::cout << '\n';

    std::istringstream input{"1 2 3"};

    // 视图从 input 读取，input 必须还在；前进时读走一个新值，不能回头重读同一份输入。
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

写 `r | views::filter(odd) | views::take(3)`，意思是先在 r 中找奇数，再最多取三个。
每一步创建一个视图，这些接口叫范围适配器。| 把它们按从左到右的处理顺序连起来，叫管道。

管道开头可以是现有容器，也可以是 iota 等工厂生成的范围。
`r|f|g` 先把 r 交给 f，再把 f 的结果交给 g，不需要先把每一步的结果都存进新容器。

适配器位于 `std::ranges::views`。
`std::views` 是其别名，使用 `views::` 可清楚表示范围操作。
局部引入名字可以缩短代码，但应控制命名冲突。

对输入 `1 2 3 4 5 6 7 8 0`，示例结果为 `1 3 5`。
手写循环也能完成过滤和计数，但需要自行处理这两个条件。
本例比较两种写法的结果，不假定管道总比循环快。

视图和管道通过模板组合，是否更快仍要测量。需要时也可以写完成同一任务的普通循环。
筛选和转换通常在遍历时才执行，不要依赖它们刚好被调用几次，也不要靠调用次数修改外部状态。
例如 take 只限制输出几项，推进 filter 的迭代器时仍可能继续寻找下一项。

**C++23 补充：**
`views::zip` 配对多个范围，到最短范围的末尾为止。

`ranges::to` 走过结果范围，把值存进一个新容器，这叫物化；之后结果由新容器负责保存。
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

    // 先 filter 再 take，取到的是前三个奇数；交换顺序会变成只在前三个输入里筛选。
    auto pipeline = input | std::views::filter(odd) | std::views::take(3);
    std::vector<int> selected;

    // 遍历时才检查奇偶；即使只输出三项，前进迭代器也可能继续找下一项，不能据此固定检查次数。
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

补充例使用 C++23 标准接口。
zip 配对的是原姓名和号码，使用它时两份原数据都必须还在，访问位置也必须有效。
to<vector> 把计算出的整数复制进新容器。新结果不再跟着原号码修改。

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

    // numbers 只有两项，zip 就只生成两对；gamma 没有配对号码，不会输出。
    assert(paired.size() == 2);

    // 这里的 name 和 number 引用原来的姓名和号码；auto 绑定没有把它们复制成独立数据。
    for (auto [name, number] : paired)
        std::cout << name << ": " << number << '\n';

    auto selected = numbers | std::views::transform([](int value) { return value + 1; })
                            | std::ranges::to<std::vector>();

    // selected 已经存好另一份整数；再改 numbers 不会改变 selected。
    numbers[0] = 99;

    assert(selected == std::vector<int>({11, 21}));

    std::cout << "owned:";
    for (int value : selected) std::cout << ' ' << value;
    std::cout << '\n';

    // 临时 vector 被移进 owned，由 owned 负责保存和释放；这行结束后元素仍然存在。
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

模板需要先说明参数能做什么。例如，求和需要能逐项读，排序需要能直接跳到某项。
这些编译期要求叫概念（concept）。标准库分别提供检查元素类型、迭代器操作和整个范围的概念。
优先用标准概念，可以少写自己的重复检查。

static_assert 可以确认这个具体类型是否通过概念表达式的编译期检查。
但“表达式能调用”不等于“对所有输入都遵守规则”。例如，编译器不能据此证明比较器始终满足严格弱序。
这些规则仍要由实现类型和操作的人保证。

示例：[14_05_standard_concepts_constrain_range_operations.cpp](../examples/14_ranges/14_05_standard_concepts_constrain_range_operations.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5，原书第 190—190 页。
#include <cassert>

import std;

// 把整数范围从头到尾加一遍；遍历必须能结束，每一步结果都不能超出 long 的范围。
// input_range 保证可以逐项读，integral 检查值类型是整数；它们都不保证结果不会溢出。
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

    // 这些断言分别检查 int、迭代器和 vector 范围，不是在检查同一个对象。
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
// 编译错误：要取得结果类型应写 common_type_t，原代码还漏了首行分号。
common_type<string, const char*> s1 = some_fct()
common_type<string, const char*> s2 = some_other_fct();
```

```cpp
// 编译错误：不能这样特化 common_type_t 别名；应该特化 common_type 结构体。
using common_type_t<Bigint, long> = Bigint;
```

下方完整补全使用 `common_type_t` 作为结果类型，并特化 `common_type` 结构体。
`BigInt` 中的 long 只承载示例值，不实现任意精度整数。

类型概念可以检查“是不是整数”“能否复制”“两种类型能否一起比较”等问题。
模板需要这些检查时，优先用标准名字。
下表保留原书各组清单，并列出现行标准的名称和使用要求。

| 核心类型概念 `<concepts>` | 要求概要 |
|---|---|
| `same_as<T,U>` | 两个类型相同，关系对称 |
| `derived_from<T,U>` | T 和 U 都是类；T 就是 U，或公开继承 U 且基类路径没有歧义 |
| `convertible_to<T,U>` | T 能隐式和显式转成 U，两种转换结果要一致 |
| `common_reference_with<T,U>` | 有一致的公共引用类型，两边能按要求转换过去 |
| `common_with<T,U>` | 两边能使用一致的公共类型，还要满足对应的引用关系 |
| `integral<T>` | 整数类型，包含 bool |
| `signed_integral<T>` | 有符号整数类型 |
| `unsigned_integral<T>` | 无符号整数类型，包含 bool |
| `floating_point<T>` | 浮点类型 |
| `assignable_from<T,U>` | 能把 U 赋给左值引用 T，还要满足规定的引用关系 |
| `swappable_with<T,U>` | T 与 U 两个方向都能交换，各自也能交换，并满足公共引用要求 |
| `swappable<T>` | T 左值可由 `ranges::swap` 交换 |

例如 int 和 double 一起计算时，可以先转成共同使用的 double，这叫公共类型。
common_with 检查这样的类型和引用关系能否成立，不保证转换后数值完全不变。
转换仍可能丢精度，或超出目标类型能保存的范围。

想声明公共类型的变量，要用 `common_type_t<T,U>`。
common_type<T,U> 是保存类型信息的结构体，结果在它的 type 成员里；它本身不是那个结果类型。
需要支持自定义类型时，可以按标准规则特化 std::common_type。

不能特化别名模板 `common_type_t`。
示例为 `BigInt` 与 `long` 提供双向公共类型。
实际大整数库必须另行处理溢出；此类型只演示公共类型机制。

| 比较概念 `<concepts>` / `<compare>` | 要求概要 |
|---|---|
| `equality_comparable_with<T,U>` | 两种类型能用 ==/!= 一起比较，并与公共引用上的比较一致 |
| `equality_comparable<T>` | 同类型对象能按要求用 ==/!= 比较 |
| `totally_ordered_with<T,U>` | 两种类型一起用 ==、< 等比较时，要符合一致的全序规则 |
| `totally_ordered<T>` | 同类型对象能用相等和大小比较，并遵守全序规则 |
| `three_way_comparable_with<T,U>` | 两种类型一起用 <=> 比较时，与公共引用上的比较一致 |
| `three_way_comparable<T>` | 同类型对象的 <=> 满足三路比较要求 |

目前不能通过不同参数列表重载同名概念。
所以库分别提供单类型和 `_with` 两类名字。

概念表达式为真不能自动验证所有运行期值上的全序规律。
原书注明比较概念受 Stepanov（2009）的泛型编程研究影响。

原书还给出自定义 `Boolean` 概念。
它要求接受 true、false、相等比较、取反和赋值表达式。
标准没有名为 `boolean` 的公开概念；Boolean 不是标准概念。

| 对象概念 `<concepts>` | 要求概要 |
|---|---|
| `destructible<T>` | 对象能销毁，且析构不抛异常 |
| `constructible_from<T,Args...>` | 能用这些参数创建 T，且对象可以不抛异常地销毁 |
| `default_initializable<T>` | 不传构造参数也能按规定形式创建，包括默认、值和列表初始化 |
| `move_constructible<T>` | 能用同类型右值创建 T，并支持要求的转换 |
| `copy_constructible<T>` | 支持规定的复制及移动构造形式 |
| `movable<T>` | 对象类型，可移动构造、赋值、交换 |
| `copyable<T>` | 可移动且满足复制构造与多种复制赋值 |
| `semiregular<T>` | 能默认创建，并满足 copyable 的复制和移动要求 |
| `regular<T>` | 能默认创建、复制，还能按规则做相等比较 |

一个类型如果能默认创建、复制，并提供符合要求的相等比较，就可以满足 regular，叫正则类型。
这样通用代码就能像处理整数一样使用它的值操作，行为更容易判断。

类未定义相等比较时，可能只满足半正则要求。
不能把每个具有默认构造函数的类都当成正则类型。

| 可调用概念 `<concepts>` | 要求概要 |
|---|---|
| `invocable<F,Args...>` | 可通过 `std::invoke` 调用 |
| `regular_invocable<F,Args...>` | 相等输入要稳定得到相等输出，不能修改函数对象或参数 |
| `predicate<F,Args...>` | 满足 regular_invocable，结果还能用于判断 true/false |
| `relation<F,T,U>` | T/T、U/U 和两种混合方向都能调用这个谓词 |
| `equivalence_relation<F,T,U>` | 比较还要遵守自反、对称、传递三条等价规则 |
| `strict_weak_order<F,T,U>` | 关系还满足严格弱序 |

相等输入应得到相等输出，同样的输入也应稳定得到同样结果，这叫相等保持。
invocable 主要检查能否调用；regular_invocable 还要求这种规律，并且不修改函数对象或参数。
这些规律不能只靠概念表达式证明。

相等式的关系要遵守三条规则：a 与自己等价；a 与 b 等价时 b 与 a 也等价；a 与 b、b 与 c 等价时 a 与 c 也等价。它们叫自反、对称和传递。
排序比较器检查的是“a 是否排在 b 前面”。a 不能排在自己前面；a 在 b 前、b 在 c 前，就要有 a 在 c 前。
如果 a 和 b 两个方向都不在前面，它们算同一等价组，这种分组也要能传递。这些规则合起来叫严格弱序。
因此 comp(a,b) 为 true 时，comp(b,a) 必须为 false。

比较器两个方向都返回 false，写作 `!comp(a,b) && !comp(b,a)`，就把两项看作排序等价。
这不一定与 == 相同：只按姓名比较的记录，同名即可排序等价，号码还可能不同。
不能拿 <= 当排序比较器，因为 a <= a 为 true，违反“自己不能排在自己前面”的规则。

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

// 这个自定义 Boolean 只检查列出的表达式能否使用，不是标准公开概念，也没有检查全部布尔规则。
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

    // 这里按 %2 的余数分组；负奇数余数可能是 -1，因此完整 int 输入不只有奇、偶两组。
    auto parity_equal = [](int left, int right) { return left % 2 == right % 2; };
    auto by_parity = [](int left, int right) { return left % 2 < right % 2; };

    static_assert(std::equivalence_relation<decltype(parity_equal), int, int>);
    static_assert(std::strict_weak_order<decltype(by_parity), int, int>);

    // 上面的概念检查不能证明比较规则始终正确；这里再检查 1、3 和 2 的具体结果。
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

算法要区分“能读一次”“能重复走”“能直接跳到某项”。迭代器概念检查这些访问能力。
实现可以根据能力选择不同版本。
原书清单省略了一些参数和规则，下表列出现行标准写法。

| 迭代器概念 `<iterator>` | 要求概要 |
|---|---|
| `input_or_output_iterator<I>` | 能用 ++ 前进、用 * 访问，并提供合适的差值类型 |
| `sentinel_for<S,I>` | S 能默认创建和复制，能与 I 比较是否结束，并遵守有效范围规则 |
| `sized_sentinel_for<S,I>` | 能用两个方向的相减直接算出正确距离，计算为常数时间 |
| `input_iterator<I>` | 能通过迭代器读取值，至少支持一遍输入 |
| `output_iterator<I,T>` | 能通过迭代器写入 T；必须指定写入类型 |
| `forward_iterator<I>` | 能读取、重复向前遍历，并比较同类型的两个位置 |
| `bidirectional_iterator<I>` | 在 forward_iterator 基础上，还能用 -- 往回走 |
| `random_access_iterator<I>` | 能前后走，还能在常数时间用加减或下标跳到某个位置 |
| `contiguous_iterator<I>` | 随机访问且地址与连续元素位置一致 |
| `permutable<I>` | 能重复向前走，还能通过迭代器移动和交换元素 |
| `mergeable<I1,I2,Out,Comp>` | 输入可按比较关系合并，并复制到输出 |
| `sortable<I,Comp>` | 元素能移动和交换；通过迭代器比较时要遵守严格弱序 |

输入迭代器可读取，不意味着一定禁止写入。
输出迭代器可写入，也不意味着一定禁止读取。
随机访问、连续等概念描述能力，不规定具体内部表示。

通过 sortable<I> 不代表能直接调用 ranges::sort：sortable 本身只要求前向迭代器。
范围 sort 还要能直接跳到任意位置，所以不能用于 list。
要检查实际算法的全部要求，不能只看一个概念名字。

哨兵把结束条件包装为可以与迭代器比较的对象。
原书的哨兵在遇到指定字符时停止遍历，用于输出换行前的文本。
默认构造满足 `sentinel_for` 对半正则状态的要求。

如果每次只读 *p 来找停止字符，输入中就必须在有效边界内有这个字符。
找不到还继续前进，就会读到有效存储外，是未定义行为。
补充例也保存实际末尾，先检查是否到边界，没到才读取字符。

结束条件可以是字符匹配或到达物理末尾。
`operator==` 是结束测试；C++20 可重写反向比较和 `!=`。
到达本次范围的终点后，这次遍历就应停止。
真正的存储尾后位置不能解引用；但数组内的停止字符仍可能是有效元素，只是不属于本次处理范围。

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

// 到指定字符或选定的范围末尾就结束；哨兵使用原字符数组，不负责释放，使用期间数组必须还在。
struct Sentinel {
    const char* physical_end{};
    char stop{};

    // position 必须在有效字符范围内，或刚好等于 physical_end；这个函数不能检查任意指针是否合法。
    friend bool operator==(const char* position, Sentinel sentinel)
    {
        // 先比较边界；已到边界时 || 右边不再执行，不会读取 *position。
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

    // finish 指向字符串末尾的空字符；复制到这里就结束，不复制空字符，也不要求输入一定有换行。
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

迭代器概念检查一个位置能做什么，范围概念则检查整段数据能怎样访问。
可以用不同概念写同名函数的不同版本，让编译器根据输入能力选择。

| 范围概念 `<ranges>` | 要求概要 |
|---|---|
| `range<R>` | 能取得起点迭代器和结束哨兵 |
| `sized_range<R>` | 能在摊还常数时间取得元素数，不用每次完整遍历 |
| `view<R>` | 可遍历、可移动，enable_view 为真，还要满足视图的复杂度规则 |
| `common_range<R>` | 首迭代器与哨兵类型相同 |
| `input_range<R>` | 迭代器能读取元素，至少支持一遍输入 |
| `output_range<R,T>` | 可以通过迭代器写入 T；必须指定要写哪种类型 |
| `forward_range<R>` | 能重复从头向前遍历 |
| `bidirectional_range<R>` | 在 forward_range 基础上，还能往回走 |
| `random_access_range<R>` | 能在常数时间直接跳到指定位置 |
| `contiguous_range<R>` | 连续迭代器与 data 所指元素地址一致 |

common_range 检查 begin/end 的类型是否相同，不是在找元素的公共类型。
view 可以只支持移动，也可以负责保存元素。
sized_range 要求能按规定的复杂度取得正确大小，不只是看看有没有一个叫 size 的成员。

本例写了两个同名求和函数。
vector 可以直接用下标，所以选随机访问版本；list 不能直接用下标，所以选一般输入版本。
两种版本都求出同一总和，输出也会说明选择了哪一种。

filter 要跳过不匹配值，找下一项可能先检查很多源元素，所以常不能直接取得大小或按下标跳转。
istream_view 则只支持一遍输入读取。
原容器有某种能力，不代表加了适配器之后还保留它。

示例：[14_05_03_range_categories_views_and_overload_selection.cpp](../examples/14_ranges/14_05_03_range_categories_views_and_overload_selection.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5.3，原书第 193—194 页。
#include <cassert>

import std;

// 从头到尾加一遍。元素要能加进 long，遍历必须能结束，每一步结果都不能超出 long 的范围。
// 如果传入输入流范围，读过的数据会被消耗，不能期待再次得到同一批值。
template<std::ranges::input_range R>
long sum_range(R&& range)
{
    std::cout << "input path\n";

    long sum = 0;
    for (auto value : range) sum += value;
    return sum;
}

// 通过下标逐项求和。元素要能加进 long，每一步结果都不能超出 long 的范围。
// range 使用的数据必须还在，遍历必须能结束；函数返回总和，不保存访问位置。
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

    // vector 既能逐项读又能直接跳到指定位置，所以编译器选择要求更强的随机访问版本。
    const auto first = sum_range(vector);
    const auto second = sum_range(list);

    assert(first == 6 && second == 6);

    // 要找筛选后的第 n 项，可能先跳过好几个源元素；不能因为原数据是 vector 就对这个视图直接用下标。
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

1. 不想重复写 begin/end 时，用能直接接收范围的算法。
2. 范围算法写全 std::ranges:: 名称，或明确用 using 引入，避免与传统算法混淆。
3. 现有视图或工厂生成的范围，都可以用适配器接成管道。
4. 想按某个条件结束时，写一个能与迭代器比较的哨兵。
5. 用 static_assert 检查某个类型是否通过概念表达式；实际行为规则仍要另外保证。
6. 需要的算法还不接收范围时，可以写包装，但要检查内部调用的全部要求。
7. 常按值使用的类型，尽量支持默认创建、复制和相等比较，满足 regular。
8. 适用时优先使用标准库概念。
9. 允许并行执行时，要避免未经同步修改共享数据，也不能让调用互相等待形成死锁。

示例：[14_06_constrained_pipeline_and_finite_generation.cpp](../examples/14_ranges/14_06_constrained_pipeline_and_finite_generation.cpp)。完整模块补充：C++23；不含模块导入：C++20。

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.6，原书第 194—194 页。
#include <cassert>

import std;

int main()
{
    // take 限制取到三项，不限制为了找匹配值检查多少项；这里很快能找到三个奇数，不会让 int 溢出。
    auto finite = std::views::iota(1) | std::views::filter([](int value) { return value % 2 != 0; })
                                    | std::views::take(3);
    static_assert(std::ranges::view<decltype(finite)>);
    static_assert(std::ranges::input_range<decltype(finite)>);

    // iota 没有上界，先用 take 限制结果数量，算法才可以走完整个结果范围。
    int sum = 0;

    // 每次读到一个奇数就调用 lambda；引用捕获让它们都加进外面的同一个 sum。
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
