# 12 数值计算（Numerics）

本章依据 2014 年版第 12 章，书页 133—139（PDF 第 144—150 页）。
原文以 C++11 为背景。后续标准补充和原书语义修正均在对应小节标出。
章首题句：计算的目的在于理解，而非数字。—— R. W. Hamming

补句：但对学习者，数字往往是通向理解的较好途径。—— A. Ralston

本章每个编号节都有独立示例。代码块与链接文件逐字一致，输出取自实际运行。
所有示例按 C++23 编译运行，并按标注的最低标准再次编译运行。
通用验证命令（在 `a-tour-of-cpp-1st-edition/` 中运行，替换示例文件名）：

```bash
clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread examples/NN/NN_SS.cpp -o /tmp/cpp-tour-example
/tmp/cpp-tour-example
```

## 12.1 引言（Introduction）

原书：书页 133（PDF 第 144 页起）。

C++ 最初并非主要为数值计算设计。
数值计算常是数据库、网络、仪器控制、图形、仿真或金融分析等大型系统的一部分。
C++ 可将这些任务组合起来；数值方法需要复杂数据结构时，也可使用类型、容器和抽象机制。

因此 C++ 广泛用于科学、工程、金融及复杂数值问题。
本章介绍标准库的数学函数、数值算法、复数、随机数、数值数组和类型范围。
复杂任务通常还需专门数值库，以及对模型、精度、稳定性和输入条件的判断。

下面组合容器、内积和平方根计算向量长度，用容差检查结果。

最低标准：C++11。[独立示例](../examples/12_numerics/12_01_inner_product_and_vector_length.cpp)

```cpp
// 对应《A Tour of C++》§12.1（Introduction）；原书第 133 页。
// 重点：把数值算法与数学函数组合起来，明确输入类型和浮点误差检查。

#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <vector>

int main()
{
    // 容器保存向量分量，数值计算可嵌入更大的程序。
    const std::vector<double> readings{3.0, 4.0};
    // 向量与自身的内积得到长度的平方；0.0 选择 double，两输入范围同长。
    const double squared_length = std::inner_product(readings.begin(), readings.end(), readings.begin(), 0.0);
    // 平方和非负，满足实数 sqrt 定义域。
    const double length = std::sqrt(squared_length);
    // 用适合本例尺度的绝对容差，避免浮点精确相等断言。
    assert(std::abs(length - 5.0) < 1e-12);
    std::cout << "length=" << length << '\n';
}
```

实际输出：

```text
length=5
```

## 12.2 数学函数（Mathematical Functions）

原书：书页 134（PDF 第 145 页起）。

`<cmath>` 提供 `float`、`double`、`long double` 数学重载。
这里的一元实数重载返回对应浮点类型；整数实参还可选择返回 `double` 的重载。
因此，不能认为返回类型总与实参类型相同。三角函数使用弧度。

| 原书列出的函数 | 含义及主要边界 |
|---|---|
| `abs(x)` | 绝对值；整数最负值的绝对值可能无法表示 |
| `ceil(x)` | 不小于 `x` 的最小整数值，以浮点类型返回 |
| `floor(x)` | 不大于 `x` 的最大整数值，以浮点类型返回 |
| `sqrt(x)` | 平方根，实数输入要求非负 |
| `cos(x)` | 余弦 |
| `sin(x)` | 正弦 |
| `tan(x)` | 正切 |
| `acos(x)` | 反余弦；实数输入 `[-1,1]`，主值 `[0,π]` |
| `asin(x)` | 反正弦；实数输入 `[-1,1]`，主值 `[-π/2,π/2]` |
| `atan(x)` | 反正切，返回主值 |
| `sinh(x)` | 双曲正弦 |
| `cosh(x)` | 双曲余弦 |
| `tanh(x)` | 双曲正切 |
| `exp(x)` | 以 `e` 为底的指数 |
| `log(x)` | 自然对数；正数有有限实数结果，零为极点错误，负数为定义域错误 |
| `log10(x)` | 以十为底的对数，实数定义域与 `log` 相同 |

`<complex>` 提供部分复数重载，并非每项都有，例如 `ceil`、`floor` 没有。
`<cmath>` 还提供 `pow` 等函数，`<cstdlib>` 也提供部分数值函数。
原书还引用 ISO/IEC 29124:2010 特殊数学函数标准。

**C++17 补充：**标准库纳入一批特殊数学函数。
具体编译器和标准库仍需核对支持情况。

原书调用前清除 `<cerrno>` 的 `errno`，再检查 `EDOM` 或 `ERANGE`。
**实现条件：**报告方式由 `math_errhandling` 指示，不能只假定 `errno`。

| 支持位 | 对应检查 |
|---|---|
| `MATH_ERRNO` | `EDOM` 为定义域错误，`ERANGE` 为范围错误 |
| `MATH_ERREXCEPT` | 用 `<cfenv>` 清除并检查浮点异常标志 |

实现不支持某种报告途径时，不能根据“标志未变化”断定调用成功。
下面检查 `sqrt(-1)` 的定义域报告和 `pow(max,2)` 的溢出报告。

优化器可能把常量计算折叠成结果，跳过库调用。
`volatile` 结果变量不能保证产生错误报告。
本例通过运行期读取的函数指针调用数学库。

这些调用演示数学库的错误处理，不属于 C++ 未定义行为。
示例不会将错误结果转成整数，也不会对它执行其他危险操作。

验证未启用会改变错误处理语义的 fast-math 选项。

最低标准：C++11。[独立示例](../examples/12_numerics/12_02_math_errors_and_floating_point_tolerance.cpp)

```cpp
// 对应《A Tour of C++》§12.2（Mathematical Functions）；原书第 134 页。
// 重点：检查数学库的定义域、溢出报告及显示精度，区分 errno 与浮点异常途径。

#include <cassert>
#include <cerrno>
#include <cfenv>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

int main()
{
    // double 实参选择对应的 sqrt 重载。
    const double root = std::sqrt(2.0);
    // 平方运算可能舍入，使用适合本例的容差检查。
    assert(std::abs(root * root - 2.0) < 1e-12);
    // 显示六位小数，不改变内部精度。
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "sqrt(2)=" << root << '\n';
    // ceil 向正无穷方向取整，floor 向负无穷方向取整；结果仍为浮点值。
    std::cout << "ceil(-1.2)=" << std::ceil(-1.2) << " floor(-1.2)=" << std::floor(-1.2) << '\n';

    // 通过运行期读取的指针调用库函数，避免优化折叠错误测试。
    using UnaryMath = double (*)(double);
    using BinaryMath = double (*)(double, double);
    UnaryMath volatile call_sqrt = std::sqrt;
    BinaryMath volatile call_pow = std::pow;
    // volatile 限定指针对象，在这里不用于线程同步。

    // 清除旧状态，使报告对应于本次调用。
    errno = 0;
    std::feclearexcept(FE_ALL_EXCEPT);
    // 负数不在实数 sqrt 定义域；不对错误结果转整数。
    const double domain_result = call_sqrt(-1.0);
    static_cast<void>(domain_result);
    // 按支持位检查 errno 的 EDOM 或异常标志 FE_INVALID。
    const bool domain_reported = ((math_errhandling & MATH_ERRNO) && errno == EDOM)
        || ((math_errhandling & MATH_ERREXCEPT) && std::fetestexcept(FE_INVALID));
    // 至少一种支持的途径报告错误，不能只假定 errno。
    assert(domain_reported);

    errno = 0;
    std::feclearexcept(FE_ALL_EXCEPT);
    // 最大有限值的平方超出范围，这是数学库范围错误。
    const double range_result = call_pow(std::numeric_limits<double>::max(), 2.0);
    static_cast<void>(range_result);
    // 按支持位检查 ERANGE 或 FE_OVERFLOW。
    const bool range_reported = ((math_errhandling & MATH_ERRNO) && errno == ERANGE)
        || ((math_errhandling & MATH_ERREXCEPT) && std::fetestexcept(FE_OVERFLOW));
    assert(range_reported);
    // 只输出报告状态，不依赖 NaN 或无穷的文本格式。
    std::cout << std::boolalpha << "domain reported=" << domain_reported << '\n';
    std::cout << "range reported=" << range_reported << '\n';
}
```

实际输出：

```text
sqrt(2)=1.414214
ceil(-1.2)=-1.000000 floor(-1.2)=-2.000000
domain reported=true
range reported=true
```

## 12.3 数值算法（Numerical Algorithms）

原书：书页 135（PDF 第 146 页起）。

`<numeric>` 的算法操作迭代器范围，不局限于连续数组。
满足迭代器和元素要求的 `list`、`vector` 等都可使用。
使用接收自定义运算的重载，还可完成其他组合计算。

记输入为 `[b,e)`，初值为 `i`，输出起点为 `out`。

| 算法及重载 | 行为 |
|---|---|
| `accumulate(b,e,i)` | 从 `i` 开始，依次加上各元素 |
| `accumulate(b,e,i,f)` | 用 `f` 替代加法，按输入顺序累积 |
| `inner_product(b,e,b2,i)` | 从 `i` 开始，累加两个范围对应元素的乘积 |
| `inner_product(b,e,b2,i,f,f2)` | 用 `f2` 合并一对元素，再用 `f` 累积 |
| `partial_sum(b,e,out)` | 写出首项、前两项之和、前三项之和等前缀和 |
| `partial_sum(b,e,out,f)` | 用 `f` 替代前缀加法 |
| `adjacent_difference(b,e,out)` | 首项不变，其余项为当前项减前一项 |
| `adjacent_difference(b,e,out,f)` | 首项不变，其余项用 `f(当前项,前一项)` |
| `iota(b,e,v)` | 依次写入 `v`、`v+1`、`v+2` 等值 |

前缀和、相邻差返回最后写入位置之后的迭代器，输出空间须足够。
内积的第二范围至少与第一范围同长。
前缀和、相邻差也允许输出从输入首项开始，进行原地操作。

`accumulate` 的初值决定累积类型。
浮点求和用 `0.0`；写成 `0` 会采用整数累积，并可能逐步截断。
顺序累积仍有舍入误差，不能由数学等式要求浮点精确相等。

**原书更正：**`iota` 先赋值再递增，从 `v` 开始；原表误写为先 `++v`。
下面保留浮点列表求和，指定显示精度，避免把原文注释当成精确输出。
其余小整数示例覆盖默认和全部自定义运算重载。

最低标准：C++11。[独立示例](../examples/12_numerics/12_03_reductions_prefix_sums_differences_and_iota.cpp)

```cpp
// 对应《A Tour of C++》§12.3（Numerical Algorithms）；原书第 135 页。
// 重点：数值算法的初值类型、输入输出范围和自定义操作，核对 iota 起点。

#include <cassert>
#include <cmath>
#include <functional>
#include <iomanip>
#include <iostream>
#include <list>
#include <numeric>
#include <vector>

void print_values(const std::vector<int>& values)
{
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

int main()
{
    // 迭代器算法不要求连续存储，list 也可参与累积。
    const std::list<double> readings{1, 2, 3, 4, 5, 9999.99999};
    // 0.0 决定 double 累积；整数 0 会改变每步转换。
    const double sum = std::accumulate(readings.begin(), readings.end(), 0.0);
    // 容差检查数值；显示位数不代替误差分析。
    assert(std::abs(sum - 10014.99999) < 1e-8);
    std::cout << std::fixed << std::setprecision(5) << "sum=" << sum << '\n';

    const std::vector<int> left{1, 2, 3};
    const std::vector<int> right{10, 20, 30};
    // 乘积初值用 1；若用 0，乘积会一直为零。
    const int product = std::accumulate(left.begin(), left.end(), 1, std::multiplies<int>{});
    // 第二范围至少与第一范围同长。
    const int dot = std::inner_product(left.begin(), left.end(), right.begin(), 0);
    // 先合并每对元素再累积；两个 plus 计算配对和。
    const int pair_sum = std::inner_product(left.begin(), left.end(), right.begin(), 0,
        std::plus<int>{}, std::plus<int>{});
    assert(product == 6 && dot == 140 && pair_sum == 66);
    std::cout << "product=" << product << " dot=" << dot << " pair_sum=" << pair_sum << '\n';

    // 先创建同长输出；写入算法不会自动扩大 vector。
    std::vector<int> sums(left.size());
    std::vector<int> products(left.size());
    std::vector<int> differences(left.size());
    std::vector<int> adjacent_sums(left.size());
    // 默认重载输出前缀和，自定义乘法输出前缀积。
    std::partial_sum(left.begin(), left.end(), sums.begin());
    std::partial_sum(left.begin(), left.end(), products.begin(), std::multiplies<int>{});
    // 首项复制，其余作差；本例从整数前缀和恢复输入。
    std::adjacent_difference(sums.begin(), sums.end(), differences.begin());
    // 首项不变，其余计算 f(当前项,前一项)。
    std::adjacent_difference(left.begin(), left.end(), adjacent_sums.begin(), std::plus<int>{});
    // 小整数无溢出或舍入；浮点不保证精确恢复。
    assert(differences == left);
    print_values(sums);
    print_values(products);
    print_values(differences);
    print_values(adjacent_sums);
    // iota 先写 v，再递增；修正原表从 v+1 开始的说法。
    std::iota(sums.begin(), sums.end(), 7);
    assert(sums == std::vector<int>({7, 8, 9}));
    print_values(sums);
}
```

实际输出：

```text
sum=10014.99999
product=6 dot=140 pair_sum=66
1 3 6 
1 2 6 
1 2 3 
1 3 5 
7 8 9 
```

## 12.4 复数（Complex Numbers）

原书：书页 135—136（PDF 第 146—147 页）。

`<complex>` 的 `complex<T>` 用两个标量表示实部和虚部。
标准保证 `float`、`double`、`long double` 特化，对应不同浮点精度。
仅凭模板形式，不能认定其他标量类型也得到标准支持。

省略的实部和虚部默认为零，用 `real()`、`imag()` 读取。
复数支持算术、复合赋值，以及平方根、幂、指数、对数、三角函数等数学操作。
`abs` 返回模长，`norm` 返回模长平方，`conj` 返回共轭。

复数平方根可处理负实数，实数 `sqrt` 则对负输入报告定义域错误。
浮点复数仍有舍入误差和函数主值分支，不能以精确相等代替数值分析。

原书混用 `complex<float>`、`complex<double>` 和整数标量展示运算。
C++11 相关非成员模板通常要求两侧标量同型，推导不会先统一它们。
`fl + sqrt(db)`、`fl * 3` 等不能直接匹配这些重载。

**C++11 修正：**先把复数转换为共同精度，并使用匹配的浮点标量。
本例展示加乘、平方根和幂，也保留原书的标量复合赋值与倒数幂任务。
倒数要求除数非零，结果用模长容差检查。

**原书片段与补全。** 原页 `fl + sqrt(db)` 混合两种复数精度，另外 `fl*3`、`1/fl` 的整数与浮点类型推导不匹配。下例保留三个原操作，先统一相关操作的精度，依赖 `<complex>`；调用前要求 `fl` 非零。

```cpp
void f(std::complex<float> fl, std::complex<double> db)
{
    std::complex<long double> ld{
        std::complex<double>{fl} + std::sqrt(db)
    };
    db += std::complex<double>{fl * 3.0F};
    fl = std::pow(1.0F / fl, 2);
    static_cast<void>(ld);
}
```

最低标准：C++11。[独立示例](../examples/12_numerics/12_04_complex_type_matching_and_arithmetic.cpp)

```cpp
// 对应《A Tour of C++》§12.4（Complex Numbers）；原书第 135 页。
// 重点：复数的标量精度匹配、数学重载和模长容差。

#include <cassert>
#include <cmath>
#include <complex>
#include <iomanip>
#include <iostream>

int main()
{
    // 构造参数是实部、虚部；标准保证三个浮点类型特化。
    const std::complex<float> narrow{1.0F, 2.0F};
    const std::complex<double> wide{3.0, 4.0};
    // 混合复数类型不保证匹配 C++11—23 运算模板。
    // 先统一标量精度，避免模板推导失败。
    const std::complex<double> converted{narrow};
    // 两侧都是 complex<double>，匹配同一精度运算。
    const auto sum = converted + wide;
    const auto product = converted * wide;
    // 复数 sqrt 返回主值，可以处理负实数。
    const auto root = std::sqrt(std::complex<double>{-1.0, 0.0});
    // pow 支持复数底数和整数指数。
    const auto square = std::pow(converted, 2);
    // 标量须匹配精度；倒数的除数不得为零。
    auto adjusted = wide;
    adjusted += converted * 3.0;
    const auto inverse_square = std::pow(1.0 / converted, 2);
    assert(std::abs(adjusted - std::complex<double>{6.0, 10.0}) < 1e-12);
    assert(std::abs(inverse_square * square - std::complex<double>{1.0, 0.0}) < 1e-12);
    // abs 返回模长，差的模长限制两分量误差。
    assert(std::abs(sum - std::complex<double>{4.0, 6.0}) < 1e-12);
    // 用适合本例尺度的容差检查平方根性质。
    assert(std::abs(root * root + std::complex<double>{1.0, 0.0}) < 1e-12);
    // 复数显示为实部、虚部；小数位数不改变内部精度。
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "sum=" << sum << '\n' << "product=" << product << '\n';
    std::cout << "sqrt(-1)=" << root << '\n' << "square=" << square << '\n';
}
```

实际输出：

```text
sum=(4.0,6.0)
product=(-5.0,10.0)
sqrt(-1)=(0.0,1.0)
square=(-3.0,4.0)
```

## 12.5 随机数（Random Numbers）

原书：书页 136—137（PDF 第 147—148 页）。

随机数用于测试、游戏、仿真等任务；安全领域需要更严格的随机性。
`<random>` 将生成器分为两层。

| 组件 | 责任 |
|---|---|
| 引擎（engine） | 根据内部状态产生随机或伪随机值序列 |
| 分布（distribution） | 将引擎值映射成符合指定数学分布的结果 |

| 原书分布 | 范围或含义 |
|---|---|
| `uniform_int_distribution` | 闭区间 `[low,high]` 中的等概率整数 |
| `normal_distribution` | 正态分布，无固定的有限上下界 |
| `exponential_distribution` | 非负指数分布，无固定有限上界；不是“指数增长” |

引擎与分布可独立组合，形成通用接口，但初学者也需掌握更多概念。
原书用类型别名区分两者，再以 `bind(distribution,engine)` 组成骰子。
也可直接绑定临时对象，省去名称而不改变模型。

绑定对象保存副本，每次调用更新内部引擎，不是每次重建默认引擎。
lambda 也可组合两者；捕获方式决定使用副本还是外部状态。
原书的 `Rand_int` 将区间、引擎和分布放在类中，调用运算符执行 `dist(engine)`。

原书随后采样 200 次，累加频数，用星号绘制 ASCII 直方图。
各桶频数会波动，小样本外观不能证明随机质量。
原书只用 ISO 标准设施；C++11 没有通用 GUI 图形接口，项目可另选图形库。

**原书更正：**代码最大值为 8，只有九个桶，原图却出现不可能的标签 9。
本例输出确定的范围、桶数、总数，再打印九个桶的实际频数。
星号数量是当前实现的运行结果，不能当成跨实现保证。

| 可复查性与边界 | 说明 |
|---|---|
| 明确引擎和种子 | 原书主例使用 `default_random_engine` 的默认种子；选择显式引擎和种子可作为对照 |
| 引擎与分布差异 | 引擎序列有规定，分布映射不保证跨标准库产生相同样本 |
| 默认引擎 | `default_random_engine` 的具体类型由实现选择 |
| 密码学用途 | 标准伪随机引擎无密码学安全保证；固定种子不提供不可预测性 |

安全任务须使用满足自身要求的随机设施。

**原书片段与补全。** 原书先用两个类型别名展示引擎与分布，再以二参数 `Rand_int` 封装默认引擎。依赖 `<random>`、`<functional>`；这仍是伪随机序列，不保证不可预测。完整直方图已恢复同一默认引擎。

```cpp
using my_engine = std::default_random_engine;
using my_distribution = std::uniform_int_distribution<>;
my_engine re{};
my_distribution one_to_six{1,6};
auto die = std::bind(one_to_six,re);
class Rand_int {
public:
    Rand_int(int low, int high) : dist{low,high} {}
    int operator()() { return dist(re); }
private:
    std::default_random_engine re;
    std::uniform_int_distribution<> dist;
};
```

最低标准：C++11。[独立示例](../examples/12_numerics/12_05_random_engines_distributions_and_histograms.cpp)

```cpp
// 对应《A Tour of C++》§12.5（Random Numbers）；原书第 136 页。
// 重点：组合有状态引擎和分布，核对范围与计数而非跨实现样本序列。

#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

class RandInt {
public:
    // 前提 low<=high；默认构造引擎并设置均匀整数闭区间。
    RandInt(int low, int high) : engine_{}, distribution_{low, high} {}
    // 每次更新同一引擎的状态，不重建固定种子引擎。
    int operator()() { return distribution_(engine_); }
private:
    // 原书使用默认引擎，其类型由实现选择；默认种子不保证密码学不可预测性。
    std::default_random_engine engine_;
    std::uniform_int_distribution<int> distribution_;
};

int main()
{
    // bind 保存分布与引擎的副本，每次更新内部状态。
    auto die = std::bind(std::uniform_int_distribution<int>{1, 6}, std::default_random_engine{});
    // 闭区间包含两端；边界检查不证明统计质量。
    bool valid_die = true;
    for (int index = 0; index < 100; ++index) {
        const int value = die();
        valid_die = valid_die && value >= 1 && value <= 6;
    }
    constexpr int maximum = 8;
    RandInt random{0, maximum};
    // [0,8] 需要九个桶，计数初始化为零。
    std::vector<int> histogram(static_cast<std::size_t>(maximum + 1));
    for (int index = 0; index < 200; ++index) {
        const int value = random();
        // 检查边界，再转为下标类型。
        assert(value >= 0 && value <= maximum);
        ++histogram[static_cast<std::size_t>(value)];
    }
    // 总频数应为 200，各桶不要求相同。
    const int samples = std::accumulate(histogram.begin(), histogram.end(), 0);
    assert(valid_die && samples == 200);
    // 引擎序列有标准规定，分布映射可能因实现而异。
    // 以下边界、桶数和总数为不变量。
    std::cout << "die in [1,6]=" << std::boolalpha << valid_die << '\n';
    std::cout << "histogram bins=" << histogram.size() << " samples=" << samples << '\n';
    // 每个星号对应一次采样；各桶频数不保证相等。
    for (std::size_t index = 0; index < histogram.size(); ++index) {
        std::cout << index << '\t';
        for (int count = 0; count < histogram[index]; ++count) {
            std::cout << '*';
        }
        std::cout << '\n';
    }
}
```

实际输出（星号频数为当前标准库实现的结果）：

```text
die in [1,6]=true
histogram bins=9 samples=200
0	********************
1	************************
2	********************************
3	*******************************
4	***********************
5	**************
6	*****************
7	*************
8	**************************
```

## 12.6 数组数值运算（Vector Arithmetic）

原书：书页 138（PDF 第 149 页起）。

`vector` 负责保存值，采用容器、迭代器和算法接口，但没有内置的数学向量运算。
可以另加运算，但其通用性与灵活性不一定适合特定数值优化。
`<valarray>` 的 `valarray<T>` 专用于数值计算，为实现保留了优化空间。

这些设计取舍并不保证 `valarray` 在所有任务中都更快，仍须测量。
它的普通算术、复合赋值和常用数学函数均按元素执行。
原书用 `a1*3.14+a2/a1`、`a2+=a1*3.14`、`abs(a)` 展示这些操作。

| 条件 | 要求 |
|---|---|
| 数组与数组运算 | 长度相同 |
| 数组与标量运算 | 标量类型匹配元素类型 |
| 除法 | 每个除数满足运算条件；本例浮点除数均非零 |
| 下标 | 不能越界；原书 `a2[7]` 要求至少八项 |
| 表达式结果 | 实现可用代理或延迟求值；需要独立值时物化为 `valarray<T>` |

`valarray` 的跨步访问可用于多维数值计算。
`slice` 参数是起点、项数、步长；本例从八项数组中取索引 0、2。
将选择结果复制到独立数组，不保存依赖源对象寿命的切片代理。

**原书片段与补全。** 原书三次运算和最后读取第八项如下，依赖 `<valarray>`。调用者需给出同长且至少八项的数组，并确保各除数满足浮点运算条件。完整程序补齐满足这些条件的八项数据及跨步访问。

```cpp
void f(std::valarray<double>& a1, std::valarray<double>& a2)
{
    std::valarray<double> a = a1*3.14 + a2/a1;
    a2 += a1*3.14;
    a = std::abs(a);
    double d = a2[7];
    static_cast<void>(d);
}
```

最低标准：C++11。[独立示例](../examples/12_numerics/12_06_valarray_arithmetic_and_strided_slices.cpp)

```cpp
// 对应《A Tour of C++》§12.6（Vector Arithmetic）；原书第 138 页。
// 重点：用数值数组表达逐元素运算，保留原书浮点运算、表达式结果与跨步索引。

#include <cassert>
#include <cstddef>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <valarray>

int main()
{
    // 补齐原书调用数据：同长且至少八项，所有除数非零。
    std::valarray<double> left{1, 2, 3, 4, 5, 6, 7, 8};
    std::valarray<double> right{8, 7, 6, 5, 4, 3, 2, 1};
    // 保留原书 double、3.14 与三个算术操作；浮点除法不是整数截断。
    std::valarray<double> result = left * 3.14 + right / left;
    // result 已物化为独立数组，不随 right 的修改变化。
    right += left * 3.14;
    // 逐元素取绝对值；本例全部结果为有限正值。
    result = std::abs(result);
    // 下标不检查越界，遍历须限定在 size 以内。
    assert(result.size() == 8 && std::abs(result[0] - 11.14) < 1e-12);
    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t index = 0; index < result.size(); ++index) {
        std::cout << result[index] << ' ';
    }
    std::cout << '\n';
    // slice 参数为起点、项数、步长；索引 0、2 均有效。
    // 从索引 0 开始，每隔两项选一个，共两项。
    // 将切片物化为独立数组，不保留对 left 的代理引用。
    const std::valarray<double> selected = left[std::slice{0, 2, 2}];
    assert(selected.size() == 2);
    std::cout << "slice=" << selected[0] << ' ' << selected[1] << '\n';
    // 原书还读取 a2[7]；这里八项保证该下标有效。
    std::cout << "a2[7]=" << right[7] << '\n';
    // sum 归约整个 right；实际效率仍需测量。
    std::cout << "sum=" << right.sum() << '\n';
}
```

实际输出：

```text
11.14 9.78 11.42 13.81 16.50 19.34 22.27 25.25 
slice=1.00 3.00
a2[7]=26.12
sum=149.04
```

## 12.7 数值极限（Numeric Limits）

原书：书页 138（PDF 第 149 页起）。

`<limits>` 的 `numeric_limits<T>` 描述数值类型的范围、精度、指数、无穷和 NaN 等性质，
可用于检查类型是否适合任务。
字节数用 `sizeof(T)`，每字节位数用 `<climits>` 的 `CHAR_BIT`，应区分接口。

| 常用成员 | 含义 |
|---|---|
| `is_signed`、`is_integer` | 是否有符号、是否为整数类型 |
| `min()` | 整数最小值；浮点最小正正规值 |
| `max()` | 最大有限值 |
| `lowest()` | 最低有限值；浮点类型为负值 |
| `digits`、`digits10` | 基数有效位数、可保持的十进制有效位数 |
| `min_exponent`、`max_exponent` | 以类型基数表示的正规值指数界限 |
| `epsilon()` | 从 1 到下一个可表示值的间隔，不是通用固定误差限 |

C++11 的 `min()`、`max()` 等是常量表达式，可用于 `static_assert`。
原书要求 `char` 有符号，且 `int` 最大值超过十万，这是程序的环境要求。
普通 `char` 是否有符号由实现选择，`int` 也不保证至少有 32 位。

本例选择标准保证的小范围，避免把机器性质当成语言规则。
实际选择类型时，须检查业务上界及中间值。
即使类型能容纳输入，也不保证后续加法或乘法不会溢出。

**原书片段与补全。** 原书的断言是在要求运行环境满足任务条件，不是在声明所有实现都具有这些性质。依赖 `<limits>`；在普通 `char` 无符号或 `int` 范围较小的实现中，它们应编译失败。后面的可移植范围检查单独作为补充。

```cpp
static_assert(std::numeric_limits<char>::is_signed,"unsigned characters!");
static_assert(100000 < std::numeric_limits<int>::max(),"small ints!");
```

最低标准：C++11。[独立示例](../examples/12_numerics/12_07_numeric_limits_and_type_ranges.cpp)

```cpp
// 对应《A Tour of C++》§12.7（Numeric Limits）；原书第 138 页。
// 重点：用类型性质检查数值适用范围，区分浮点 min 与 lowest。

#include <cassert>
#include <iostream>
#include <limits>

int main()
{
    // 检查标准保证的最小范围，不假定 int 32 位或 char 有符号。
    static_assert(std::numeric_limits<int>::max() >= 32767, "required int range");
    // is_integer 查询类型，不查询对象值。
    static_assert(std::numeric_limits<unsigned int>::is_integer, "integer type required");
    // max 是 constexpr，可在编译期检查所需输入范围。
    constexpr int required_maximum = 10000;
    static_assert(std::numeric_limits<int>::max() >= required_maximum, "input does not fit");
    // 浮点 min 是最小正正规值；非正规值另看 denorm_min。
    const bool normal_positive = std::numeric_limits<double>::min() > 0.0;
    // lowest 是最低有限值，与正值 min 不同。
    const bool lowest_negative = std::numeric_limits<double>::lowest() < 0.0;
    // 只检查符号性质；输入能装下不保证中间运算不溢出。
    assert(normal_positive && lowest_negative);
    std::cout << std::boolalpha;
    std::cout << "int supports 10000=" << (std::numeric_limits<int>::max() >= required_maximum) << '\n';
    std::cout << "double min positive=" << normal_positive << '\n';
    std::cout << "double lowest negative=" << lowest_negative << '\n';
}
```

实际输出：

```text
int supports 10000=true
double min positive=true
double lowest negative=true
```

## 12.8 建议（Advice）

原书：书页 138（PDF 第 149 页起）。

以下保留原书全部 10 条建议。

1. 本章内容在 Stroustrup《The C++ Programming Language》第 4 版（2013）第 40 章中有更详细说明。
2. 数值问题往往有细微条件；对数学部分没有把握时，应请教专业人员、实验验证，或两者结合（§12.1）。
3. 严肃的数值计算应使用库，不能只依靠语言本身的基本机制（§12.1）。
4. 根据序列计算结果前，先考虑数值算法（§12.3）。
   包括 `accumulate`、`inner_product`、`partial_sum`、`adjacent_difference`，
   然后再决定是否手写循环。
5. 用 `std::complex` 做复数算术（§12.4）。
6. 把引擎与分布组合成随机数生成器（§12.5）。
7. 检查随机数的质量是否满足任务要求；短直方图和固定种子不能证明不可预测性（§12.5）。
8. 当数值运算及实现优化比接口和元素类型的灵活性更关键时，考虑 `valarray`；实际运行效率仍需测量（§12.6）。
9. 用 `numeric_limits` 取得数值类型的性质（§12.7）。
10. 用 `numeric_limits` 检查数值类型是否足以满足用途（§12.7）。

下面用范围检查、标准累积算法和复数模长计算表达这些规则。
整数性质采用精确断言，浮点结果采用容差。
容差需结合问题尺度确定，不能把这里的常量机械套用到所有任务。

最低标准：C++11。[独立示例](../examples/12_numerics/12_08_integer_sum_and_complex_magnitude.cpp)

```cpp
// 对应《A Tour of C++》§12.8（Advice）；原书第 138 页。
// 重点：把范围检查、标准数值算法和复数运算结合起来，分别选择整数与浮点断言。

#include <cassert>
#include <cmath>
#include <complex>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

int main()
{
    // 本例范围足以容纳小整数之和，不保证任意长度求和安全。
    static_assert(std::numeric_limits<int>::max() >= 100, "sum must fit");
    // 容器管理资源，算法表达归约。
    const std::vector<int> values{1, 2, 3};
    // int 初值匹配元素，本例和为 6，无溢出。
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    // complex 保存实部与虚部，使用标准复数运算。
    const std::complex<double> point{3.0, 4.0};
    // abs 返回 double 模长，不是逐成员绝对值。
    const double length = std::abs(point);
    // 整数精确检查，浮点容差须结合问题尺度。
    assert(sum == 6 && std::abs(length - 5.0) < 1e-12);
    std::cout << "sum=" << sum << " magnitude=" << length << '\n';
}
```

实际输出：

```text
sum=6 magnitude=5
```
