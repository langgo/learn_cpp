# 17 数值计算（Numerics）

本章按第三版原有编号展开，共 11 节，含 12 条建议。
通过标准库接口介绍数学运算、序列计算与数值类型选择。

| 来源 | 内容 |
|---|---|
| 书名 | *A Tour of C++*，Third Edition，Bjarne Stroustrup |
| 版本 | 2022 年出版；2023 年版权；以 C++20 为背景 |
| ISBN | 9780136816485 |
| 原章 | Chapter 17，Numerics，书页 227—235 |
| PDF | 第 240—248 页；第 249 页为空白页 |
| 原文文件 | [第三版 PDF](../../book/A%20Tour%20of%20C%2B%2B%20-%203rd%20Edition%20%282022%2C%20C%2B%2B20%29%20-%20Bjarne%20Stroustrup.pdf) |

原章题词来自 R. W. Hamming 与 A. Ralston。
前者强调计算的目的在于理解，后者补充说明数字有助于学生理解。
这两句是原书引文，并非数值算法的正确性条件。

示例保留 `import std;`；宏仍通过对应头文件取得。
完整模块程序按 C++23 验证；原核心要求另标最低标准。
各节分别说明原书的接口错误和当前标准库缺少的功能。

## 17.1 引言（Introduction）

原书：书页 227—228；PDF 第 240—241 页。

C++ 的首要设计目标并非数值计算。
数值计算常与科学计算、数据库、网络和仪器控制结合。
图形、仿真和金融分析也需要处理数值。

数值任务常是更大系统的一部分，C++ 也能处理系统中的其他工作。
数值方法不只是对浮点向量执行循环，
复杂计算还可能需要复杂的数据结构。

因此，C++ 的数据组织与抽象机制也适用于数值任务。
科学、工程、金融等领域已积累相应的库与技术。
本章介绍标准库提供的数值设施。

下面将测量值放入容器，先算点积，再求平方根。
容器、数值算法和数学函数分别承担这些工作。
仍需单独判断数值稳定性和模型是否适用。

示例完整模块补充：C++23；不含模块导入：C++11。[独立源码](../examples/17_numerics/17_01_library_algorithms_and_numeric_work.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.1；书页 227—228。
// 重点：容器管理数据，数值库计算结果，数值任务可嵌入更大的系统。
#include <cassert>
import std;

int main()
{
    // 标准容器持有测量数据，算法无需了解数据的业务来源。
    const std::vector<double> components{3.0, 4.0};
    // 第二范围与第一范围同长；点积得到长度的平方。
    const double squared_length = std::inner_product(
        components.begin(), components.end(), components.begin(), 0.0);
    const double length = std::sqrt(squared_length);
    // 容差按本例的数值尺度选取，不是通用误差标准。
    assert(std::abs(length - 5.0) < 1e-12);
    std::cout << "components=" << components.size() << " length=" << length << '\n';
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
components=2 length=5
```



## 17.2 数学函数（Mathematical Functions）

原书：书页 228；PDF 第 241 页。

`<cmath>` 提供实数数学函数。
这些函数为 `float`、`double`、`long double` 提供对应重载。
浮点实参通常得到相同类型的结果；整数实参通常按 `double` 处理。

以下保留原书全部 18 项函数，并补充定义域和主值。
三角函数的角度以弧度表示。

| 函数 | 含义与条件 |
|---|---|
| `abs(x)` | 绝对值；整数最负值的绝对值可能不可表示 |
| `ceil(x)` | 不小于 `x` 的最小整数值；返回浮点值 |
| `floor(x)` | 不大于 `x` 的最大整数值；返回浮点值 |
| `sqrt(x)` | 平方根；实数输入需非负 |
| `cos(x)` | 余弦 |
| `sin(x)` | 正弦 |
| `tan(x)` | 正切；数学极点附近需留意误差和范围 |
| `acos(x)` | 反余弦；输入 `[-1,1]`，主值在 `[0,π]` |
| `asin(x)` | 反正弦；输入 `[-1,1]`，主值在 `[-π/2,π/2]` |
| `atan(x)` | 反正切；主值在 `[-π/2,π/2]` |
| `sinh(x)` | 双曲正弦 |
| `cosh(x)` | 双曲余弦 |
| `tanh(x)` | 双曲正切 |
| `exp(x)` | `e` 的 `x` 次幂 |
| `exp2(x)` | `2` 的 `x` 次幂；C++11 |
| `log(x)` | 自然对数；输入严格为正 |
| `log2(x)` | 以 2 为底的对数；输入严格为正；C++11 |
| `log10(x)` | 以 10 为底的对数；输入严格为正 |

`<complex>` 为常用数学函数提供复数版本，见 §17.4。
这不表示表中每个函数都有复数重载。
例如复数没有实数的大小顺序，无法据此定义 `ceil`、`floor`。

原书用 `errno` 检查数学库错误。
`<cerrno>` 提供错误状态与 `EDOM`、`ERANGE`。
每次测试前都要清零 `errno`，避免把旧错误当作新错误。

| 错误 | 原书调用 | 检查途径 |
|---|---|---|
| 定义域错误 | `sqrt(-1.0)` | `EDOM` 或 `FE_INVALID` |
| 范围溢出 | `pow(numeric_limits<double>::max(),2.0)` | `ERANGE` 或 `FE_OVERFLOW` |

**标准补充：**应通过 `math_errhandling` 查询实现支持的报告方式。
`MATH_ERRNO` 表示支持 `errno`，`MATH_ERREXCEPT` 表示支持浮点异常标志。
浮点标志由 `<cfenv>` 提供；它们不等同于 C++ 异常。

本例通过 `volatile` 函数指针实际调用运行库。
仅将结果变量声明为 `volatile`，不能防止调用被常量折叠。
不要启用破坏这些检查前提的快速数学优化。

`<cmath>`、`<cstdlib>` 还有其他数学函数。
原书还列出三种 C++17 特殊数学函数。

| 函数 | 数学用途 | 本例合法参数 |
|---|---|---|
| `beta(x,y)` | 欧拉 Beta 函数 | `2.0,3.0` |
| `riemann_zeta(x)` | 黎曼 Zeta 函数 | `2.0`；`1.0` 为极点 |
| `sph_bessel(n,x)` | 第一类球贝塞尔函数 | 阶数 `0U`、参数 `1.0` |

当前 Apple libc++ 未实现上述特殊函数。
示例保留真实标准接口，并按功能宏决定是否编译。
本地运行仅覆盖常规函数与错误报告分支。

示例完整模块补充：C++23；不含模块导入：C++11。[独立源码](../examples/17_numerics/17_02_math_domains_ranges_and_special_functions.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.2；书页 228。
// 重点：数学函数、实参精度，以及运行库如何报告定义域和范围错误。
#include <cassert>
#include <cerrno>
#include <cfenv>
#include <cmath>
#include <version>
import std;

int main()
{
    // 同型浮点重载返回同型结果；打印位数不改变计算精度。
    const double root = std::sqrt(2.0);
    assert(std::abs(root * root - 2.0) < 1e-12);
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "abs=" << std::abs(-1.2) << " ceil=" << std::ceil(-1.2)
              << " floor=" << std::floor(-1.2) << " sqrt=" << root << '\n';
    // 三角函数使用弧度；反三角函数选取规定的主值。
    std::cout << "cos=" << std::cos(0.0) << " sin=" << std::sin(0.0)
              << " tan=" << std::tan(0.0) << '\n';
    std::cout << "acos=" << std::acos(0.0) << " asin=" << std::asin(0.0)
              << " atan=" << std::atan(0.0) << '\n';
    std::cout << "sinh=" << std::sinh(0.0) << " cosh=" << std::cosh(0.0)
              << " tanh=" << std::tanh(0.0) << '\n';
    // 对数输入严格为正；底数由函数名称决定。
    std::cout << "exp=" << std::exp(1.0) << " exp2=" << std::exp2(3.0)
              << " log=" << std::log(1.0) << " log2=" << std::log2(8.0)
              << " log10=" << std::log10(100.0) << '\n';

    using UnaryMath = double (*)(double);
    using BinaryMath = double (*)(double, double);
    // volatile 修饰指针对象，使测试实际调用运行库，避免常量折叠。
    UnaryMath volatile call_sqrt = std::sqrt;
    BinaryMath volatile call_pow = std::pow;
    errno = 0;
    std::feclearexcept(FE_ALL_EXCEPT);
    const double domain_result = call_sqrt(-1.0);
    static_cast<void>(domain_result);
    // 根据 math_errhandling 的支持位检查错误报告，不假定一定使用 errno。
    const bool domain_reported = ((math_errhandling & MATH_ERRNO) && errno == EDOM)
        || ((math_errhandling & MATH_ERREXCEPT) && std::fetestexcept(FE_INVALID));
    assert(domain_reported);
    errno = 0;
    std::feclearexcept(FE_ALL_EXCEPT);
    const double range_result = call_pow(std::numeric_limits<double>::max(), 2.0);
    static_cast<void>(range_result);
    const bool range_reported = ((math_errhandling & MATH_ERRNO) && errno == ERANGE)
        || ((math_errhandling & MATH_ERREXCEPT) && std::fetestexcept(FE_OVERFLOW));
    assert(range_reported);
    std::cout << std::boolalpha << "domain reported=" << domain_reported
              << " range reported=" << range_reported << '\n';
    // 此处使用 C++17 标准接口；当前 libc++ 缺少该组件，此分支未执行。
#if defined(__cpp_lib_math_special_functions) && __cpp_lib_math_special_functions >= 201603L
    std::cout << "beta(2,3)=" << std::beta(2.0, 3.0)
              << " zeta(2)=" << std::riemann_zeta(2.0)
              << " spherical_bessel(0,1)=" << std::sph_bessel(0U, 1.0) << '\n';
#else
    std::cout << "special math functions: unavailable in this library\n";
#endif
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
abs=1.200000 ceil=-1.000000 floor=-2.000000 sqrt=1.414214
cos=1.000000 sin=0.000000 tan=0.000000
acos=1.570796 asin=0.000000 atan=0.000000
sinh=0.000000 cosh=1.000000 tanh=0.000000
exp=2.718282 exp2=8.000000 log=0.000000 log2=3.000000 log10=2.000000
domain reported=true range reported=true
special math functions: unavailable in this library
```

浮点输出记录本次运行结果，末位数字可能因实现而异。
特殊数学函数分支需要实现 C++17 对应组件的标准库。
功能宏为 `__cpp_lib_math_special_functions >= 201603L`。

## 17.3 数值算法（Numerical Algorithms）

原书：书页 229；PDF 第 242 页。

`<numeric>` 让常见数值操作适用于序列。
算法通过迭代器读取输入，通过函数参数选择运算。
常用运算也有无需指定操作的默认重载。

下表采用半开区间 `[b,e)`，`out` 指向容量足够的输出空间。
`b2` 指向的第二输入范围至少与第一范围同长。

| 原书接口 | 行为 |
|---|---|
| `accumulate(b,e,i)` | 从 `i` 开始，依输入顺序以 `+` 累积 |
| `accumulate(b,e,i,f)` | 用二元函数 `f` 代替 `+` |
| `inner_product(b,e,b2,i)` | 将对应项相乘，再从 `i` 开始求和 |
| `inner_product(b,e,b2,i,f,f2)` | 用 `f2` 合并对应项，用 `f` 累积 |
| `partial_sum(b,e,out)` | 输出依次包含首项到当前项的前缀和 |
| `partial_sum(b,e,out,f)` | 用 `f` 代替加法计算前缀结果 |
| `adjacent_difference(b,e,out)` | 首项照抄，后续输出当前输入减前一输入 |
| `adjacent_difference(b,e,out,f)` | 后续输出 `f(当前输入,前一输入)` |
| `iota(b,e,v)` | 先写 `v` 再递增，形成 `v,v+1,v+2,...`；C++11 |
| `gcd(n,m)` | 整数的最大公约数；C++17 |
| `lcm(n,m)` | 整数的最小公倍数；C++17 |
| `midpoint(n,m)` | 两值中点；避免普通相加溢出；C++20 |

原书用 `list<double>` 对六个浮点值求和。
`0.0` 决定累积类型是 `double`。
若改成整数 `0`，每次累积结果都转换回整数。

这些算法不限于连续存储，也不限于 `vector`。
例如 `list` 能提供适合顺序累积的迭代器。
各算法仍有自身的迭代器类别与运算要求。

默认运算适合常用任务，定制运算可用于计算前缀积等结果。
`partial_sum` 与 `adjacent_difference` 不会自动扩容。
将结果写入容器时，应先创建足够多的元素。

对整数前缀和再求相邻差，可以恢复本例的输入。
浮点舍入可能破坏这种精确恢复关系。
整数运算还需避免中间值溢出。

`gcd` 要求输入绝对值可由公共结果类型表示。
`lcm` 还要求结果可表示；不要把它们用作溢出探测器。
两输入均为零时 `gcd` 为零；任一输入为零时 `lcm` 为零。

整数 `midpoint` 遇到半整数时向第一实参舍入。
浮点版本至多产生一次不精确运算。
指针版本要求两指针位于同一数组对象或其尾后位置。

示例完整模块补充：C++23；不含模块导入：C++20。[独立源码](../examples/17_numerics/17_03_reductions_scans_differences_and_integer_utilities.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §17.3；书页 229。
// 重点：初值类型、可替换运算、前缀结果与整数数值工具。
#include <cassert>
import std;

void print_values(const char* label, const std::vector<int>& values)
{
    std::cout << label;
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}

int main()
{
    const std::list<double> readings{1, 2, 3, 4, 5, 9999.99999};
    // 0.0 使累积器类型为 double；若用 0，每次累积后都会转回整数。
    const double sum = std::accumulate(readings.begin(), readings.end(), 0.0);
    std::cout << std::fixed << std::setprecision(5) << "sum=" << sum << '\n';
    const std::vector<int> left{1, 2, 3};
    const std::vector<int> right{10, 20, 30};
    const int product = std::accumulate(left.begin(), left.end(), 1, std::multiplies<int>{});
    // 第二范围必须足够长；自定义运算先合并每对元素，再累积。
    const int dot = std::inner_product(left.begin(), left.end(), right.begin(), 0);
    const int pair_sum = std::inner_product(left.begin(), left.end(), right.begin(), 0,
        std::plus<int>{}, std::plus<int>{});
    assert(product == 6 && dot == 140 && pair_sum == 66);
    std::cout << "product=" << product << " dot=" << dot << " pair_sum=" << pair_sum << '\n';
    // 输出算法不会扩大容器，需提前创建相同数量的元素。
    std::vector<int> sums(left.size()), products(left.size());
    std::vector<int> differences(left.size()), adjacent_sums(left.size());
    std::partial_sum(left.begin(), left.end(), sums.begin());
    std::partial_sum(left.begin(), left.end(), products.begin(), std::multiplies<int>{});
    // 首项照抄；后续项由相邻输入计算，本例从整数前缀和恢复输入。
    std::adjacent_difference(sums.begin(), sums.end(), differences.begin());
    std::adjacent_difference(left.begin(), left.end(), adjacent_sums.begin(), std::plus<int>{});
    assert(differences == left);
    print_values("prefix sum:", sums);
    print_values("prefix product:", products);
    print_values("differences:", differences);
    print_values("adjacent sums:", adjacent_sums);
    // 先写初值，再递增；输出为 7、8、9。
    std::iota(sums.begin(), sums.end(), 7);
    print_values("iota:", sums);
    const int divisor = std::gcd(18, 24);
    const int multiple = std::lcm(18, 24);
    // midpoint 避免直接相加溢出；两整数相距奇数时，结果向第一实参舍入。
    const int middle = std::midpoint(std::numeric_limits<int>::max() - 2,
                                     std::numeric_limits<int>::max());
    assert(divisor == 6 && multiple == 72);
    assert(middle == std::numeric_limits<int>::max() - 1);
    std::cout << "gcd=" << divisor << " lcm=" << multiple
              << " midpoint safe=" << std::boolalpha
              << (middle == std::numeric_limits<int>::max() - 1) << '\n';
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
sum=10014.99999
product=6 dot=140 pair_sum=66
prefix sum: 1 3 6
prefix product: 1 2 6
differences: 1 2 3
adjacent sums: 1 3 5
iota: 7 8 9
gcd=6 lcm=72 midpoint safe=true
```

原书的求和注释只给出近似显示值；本例按五位小数打印。
显示精度与累积精度彼此独立。

### 17.3.1 并行数值算法（Parallel Numerical Algorithms）

原书：书页 229—230；PDF 第 242—243 页。

**原书归约输入（第 230 页）：**保留六项浮点数据与默认初值类型。

```cpp
import std;
using namespace std;
using namespace std::execution;
void user()
{
    vector<double> v{1, 2, 3, 4, 5, 9999.99999};
    auto s = reduce(v.begin(), v.end());
    vector<double> large; // 实际使用前填入大量数据
    auto s2 = reduce(par_unseq, large.begin(), large.end());
}
```

重排后浮点结果可能不同；空 large 的求和结果为零，但不代表性能场景。
下方小整数例用于检查算法接口与扫描结果，不替换原浮点输入。

`<numeric>` 提供可重新分组的归约与扫描算法。
与顺序算法相比，它们允许不指定运算顺序。
执行策略规定允许采用的执行方式，见 §13.6。

| `<execution>` 策略 | 允许的执行方式 | 引入版本 |
|---|---|---|
| `std::execution::seq` | 顺序执行 | C++17 |
| `std::execution::par` | 可以在多线程中并行 | C++17 |
| `std::execution::par_unseq` | 可以并行并采用不排序执行 | C++17 |
| `std::execution::unseq` | 可以在一个线程中不排序执行 | C++20 |

策略允许并行，不保证启动线程或提高速度。
原书末段的 `sec`、`unsec`、`par_unsec` 是拼写错误。
这里采用标准名称 `seq`、`unseq`、`par_unseq`。

下表保留原书的九行接口，并补齐必要参数。
`add` 为归约操作，`f` 为单元素变换，`i` 为初值。
表中的返回值是值或输出尾后迭代器。

| 可编译的标准接口形式 | 行为 |
|---|---|
| `reduce(b,e,i)` | 从 `i` 归约，可重新分组或重排 |
| `reduce(b,e)` | 初值为输入值类型的 `{}` |
| `reduce(pol,b,e,i)` | 带策略，指定初值 |
| `reduce(pol,b,e)` | 带策略，初值为输入值类型的 `{}` |
| `exclusive_scan(pol,b,e,out,i)` | 输出当前项之前的前缀归约，包含初值 |
| `inclusive_scan(pol,b,e,out)` | 输出包含当前项的前缀归约 |
| `transform_reduce(pol,b,e,i,add,f)` | 先变换各项，再归约为一个值 |
| `transform_exclusive_scan(pol,b,e,out,i,add,f)` | 变换后进行排除当前项的扫描 |
| `transform_inclusive_scan(pol,b,e,out,add,f,i)` | 变换后进行包含当前项的扫描 |

**原书接口更正：**`exclusive_scan` 不能省略初值。
三个单范围 `transform_*` 调用需要归约操作参数。
参数顺序也须遵循上表。

`reduce` 还可显式指定二元操作，默认使用加法。
扫描算法也有定制二元操作的重载。
除 `reduce` 外，原书还省略了无策略和可省初值的重载。

这些无策略接口也是标准接口，不等同于指定 `seq`。
`reduce` 即使不带策略，仍允许重排和重新分组。
`accumulate` 则按输入次序逐步累积。

原书对六个 `double` 值调用无初值 `reduce`。
输入值类型决定默认初值和累积类型。
随后用 `par_unseq` 对大序列求和。

并行重排可能改变浮点结果。
自定义归约操作宜满足结合律与交换律等条件。
不能把浮点加法当成精确满足这些条件的运算。

| 并行调用边界 | 要求 |
|---|---|
| 用户提供的操作 | 避免数据竞争、共享可变状态和无效输入 |
| 不排序执行 | 避免不允许向量化的同步操作；不要在操作中加锁 |
| 标准策略下抛出异常 | 用户操作抛出异常通常导致 `std::terminate` |
| 输出与输入 | 满足范围长度及算法允许的重叠条件 |
| 性能判断 | 在实际数据和实现上测量，不能仅由策略推断 |

本例使用小整数，避免舍入和溢出影响结果。
实际运行四种策略的 `reduce` 和并行 `transform_reduce`。
平方变换无共享状态、无同步、无输出副作用。

**本地支持条件：**LLVM 20 的模块与 Apple Clang 21 的头文件策略接口均需 `-fexperimental-library`。
当前 libc++ 尚未提供四种扫描算法的策略重载。
示例的默认分支实际调用无策略的标准扫描。

带执行策略的并行扫描源码保存在条件分支中。
标准库完整实现这些重载时，可定义 `LEARN_CPP_HAS_PARALLEL_SCANS` 启用。
该宏属于示例配置，不是标准功能宏。

示例完整模块补充：C++23；不含模块导入：C++20。[独立源码](../examples/17_numerics/17_03_01_cpp20_execution_policies_and_numeric_scans.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §17.3.1；书页 229—230。
// 重点：真实执行策略、可重排归约和正确的 scan/transform 参数。
#include <cassert>
import std;

void print_values(const char* label, const std::vector<int>& values)
{
    std::cout << label;
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}

int main()
{
    const std::vector<int> values{1, 2, 3, 4};
    // 整数和在本例范围内无溢出，重排不影响结果。
    const int ordinary = std::reduce(values.begin(), values.end());
    const int initialized = std::reduce(values.begin(), values.end(), 10);
    const int sequenced = std::reduce(std::execution::seq, values.begin(), values.end(), 0);
    const int unsequenced = std::reduce(std::execution::unseq, values.begin(), values.end(), 0);
    const int parallel = std::reduce(std::execution::par, values.begin(), values.end());
    const int combined = std::reduce(std::execution::par_unseq, values.begin(), values.end(), 0);
    assert(ordinary == 10 && initialized == 20 && sequenced == 10);
    assert(unsequenced == 10 && parallel == 10 && combined == 10);
    std::cout << "reduce=" << ordinary << " with init=" << initialized
              << " seq/unseq/par/par_unseq=" << sequenced << '/' << unsequenced
              << '/' << parallel << '/' << combined << '\n';
    // scan 保持输出位置的前缀含义，计算分组仍可变化。
    std::vector<int> exclusive(values.size()), inclusive(values.size());
#if defined(LEARN_CPP_HAS_PARALLEL_SCANS)
    // 仅在标准库确实实现四种并行 scan 时启用此分支。
    std::exclusive_scan(std::execution::par, values.begin(), values.end(), exclusive.begin(), 0);
    std::inclusive_scan(std::execution::par, values.begin(), values.end(), inclusive.begin());
    std::cout << "scan implementation: execution::par\n";
#else
    // 当前 libc++ 未实现并行 scan；这里实际演示无策略的标准重载。
    std::exclusive_scan(values.begin(), values.end(), exclusive.begin(), 0);
    std::inclusive_scan(values.begin(), values.end(), inclusive.begin());
    std::cout << "parallel scans unavailable: using no-policy standard scans\n";
#endif
    print_values("exclusive:", exclusive);
    print_values("inclusive:", inclusive);
    // 无共享状态的变换可供并行调用；运算不加锁、不做 I/O。
    const auto square = [](int value) { return value * value; };
    const int squared_sum = std::transform_reduce(std::execution::par,
        values.begin(), values.end(), 0, std::plus<int>{}, square);
    // 双范围重载默认将对应项相乘后求和；第二范围须足够长。
    const int dot = std::transform_reduce(std::execution::par,
        values.begin(), values.end(), values.begin(), 0);
    std::vector<int> transformed_exclusive(values.size()), transformed_inclusive(values.size());
#if defined(LEARN_CPP_HAS_PARALLEL_SCANS)
    std::transform_exclusive_scan(std::execution::par, values.begin(), values.end(),
        transformed_exclusive.begin(), 0, std::plus<int>{}, square);
    std::transform_inclusive_scan(std::execution::par, values.begin(), values.end(),
        transformed_inclusive.begin(), std::plus<int>{}, square, 0);
#else
    std::transform_exclusive_scan(values.begin(), values.end(),
        transformed_exclusive.begin(), 0, std::plus<int>{}, square);
    std::transform_inclusive_scan(values.begin(), values.end(),
        transformed_inclusive.begin(), std::plus<int>{}, square, 0);
#endif
    assert(squared_sum == 30 && dot == 30);
    assert(exclusive == std::vector<int>({0, 1, 3, 6}));
    assert(inclusive == std::vector<int>({1, 3, 6, 10}));
    assert(transformed_exclusive == std::vector<int>({0, 1, 5, 14}));
    assert(transformed_inclusive == std::vector<int>({1, 5, 14, 30}));
    std::cout << "squared sum=" << squared_sum << " dot=" << dot << '\n';
    print_values("transformed exclusive:", transformed_exclusive);
    print_values("transformed inclusive:", transformed_inclusive);
    // 大数据调用也保留相同前提；本例不把时间或实际线程数作为断言。
    const std::vector<int> large(10000, 1);
    const int large_sum = std::reduce(std::execution::par_unseq, large.begin(), large.end(), 0);
    assert(large_sum == 10000);
    std::cout << "large sum=" << large_sum << '\n';
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
reduce=10 with init=20 seq/unseq/par/par_unseq=10/10/10/10
parallel scans unavailable: using no-policy standard scans
exclusive: 0 1 3 6
inclusive: 1 3 6 10
squared sum=30 dot=30
transformed exclusive: 0 1 5 14
transformed inclusive: 1 5 14 30
large sum=10000
```

本地已经编译并运行默认分支。
四个带 `par` 的 scan 调用尚未执行。
不要据当前输出推断执行线程数、向量化方式或加速比。

## 17.4 复数（Complex Numbers）

原书：书页 230—231；PDF 第 243—244 页。

**原书混合精度操作（第 231 页）：**以下依原页保留，不作为有效程序执行。

```cpp
// 编译错误：C++11—23 非成员 complex 运算的模板推导要求匹配标量类型。
void f(complex<float> fl, complex<double> db)
{
    complex<long double> ld{fl + sqrt(db)};
    db += fl * 3;
    fl = pow(1 / fl, 2);
}
```

同一函数的必要类型补全如下，三个操作与原例保持一致。

```cpp
import std;
using namespace std;
void f(complex<float> fl, complex<double> db)
{
    complex<long double> ld{complex<double>{fl} + sqrt(db)};
    db += fl * 3.0F;
    fl = pow(1.0F / fl, 2); // 前提：fl 非零
}
```

下方完整示例补入 `fl=(1,2)`、`db=(3,4)`，这些具体参数由教程提供。

`<complex>` 提供 `std::complex<Scalar>`。
它扩展了 §5.2.1 的复数类，将标量精度作为类型参数。
标准支持 `float`、`double`、`long double` 特化。

构造参数依次为实部和虚部；省略的分量默认为零。
`real()`、`imag()` 读取对应分量。
复数支持普通算术、复合赋值及常用数学函数。

`sqrt` 和 `pow` 的复数版本都在 `<complex>`。
平方根、对数等函数使用相应主值分支。
负实数的复数平方根无需实数 `sqrt` 的定义域条件。

原书在一个函数中混用三种复数精度。
它先把单精度复数与双精度平方根相加，保存为扩展精度。
随后通过复合加法加上三倍增量，再计算倒数的平方。

**同型运算约束：**以下说明适用于 C++11—23。
非成员算术模板通常要求标量类型一致。

模板推导不会先将 `complex<float>` 与 `complex<double>` 转为同一类型。
整数标量 `3`、`1` 也会造成类型推导冲突。

| 原书表达式 | 本例的同型写法 |
|---|---|
| `fl + sqrt(db)` | 将 `fl` 转为 `complex<double>` 后相加 |
| `fl * 3` | 使用已转换复数与 `3.0` |
| `1 / fl` | 使用 `1.0F / fl` |

倒数要求复数除数非零。
提高结果存储精度，不能恢复前面已经丢失的精度。
本例根据浮点值的尺度检查误差，不断言精确相等。

| 附加常用函数 | 结果 |
|---|---|
| `abs(z)` | 模长，返回标量 |
| `norm(z)` | 模长平方，返回标量 |
| `conj(z)` | 共轭复数 |

示例完整模块补充：C++23；不含模块导入：C++11。[独立源码](../examples/17_numerics/17_04_complex_precision_and_principal_values.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.4；书页 230—231。
// 重点：复数标量类型匹配、主值平方根、复合赋值和倒数的幂。
#include <cassert>
import std;

int main()
{
    std::complex<float> narrow{1.0F, 2.0F};
    std::complex<double> wide{3.0, 4.0};
    // C++23 运算模板通常要求类型一致，先提升精度，再与复数平方根相加。
    const std::complex<double> converted{narrow};
    const std::complex<long double> extended{converted + std::sqrt(wide)};
    // 标量类型也要匹配精度；这里保留原书的三倍增量计算。
    wide += converted * 3.0;
    // 非零复数才能作分母；1.0F 匹配 complex<float>。
    narrow = std::pow(1.0F / narrow, 2);
    const auto root = std::sqrt(std::complex<double>{-1.0, 0.0});
    assert(std::abs(root * root + std::complex<double>{1.0, 0.0}) < 1e-12);
    assert(std::abs(wide - std::complex<double>{6.0, 10.0}) < 1e-12);
    assert(std::abs(narrow - std::complex<float>{-0.12F, -0.16F}) < 1e-6F);
    // abs 返回模长；conj 将虚部符号反转，norm 返回模长平方。
    const std::complex<double> point{3.0, 4.0};
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "extended=" << extended << " adjusted=" << wide
              << " inverse square=" << narrow << '\n';
    std::cout << "sqrt(-1)=" << root << " magnitude=" << std::abs(point)
              << " norm=" << std::norm(point) << " conjugate=" << std::conj(point) << '\n';
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
extended=(3.00,3.00) adjusted=(6.00,10.00) inverse square=(-0.12,-0.16)
sqrt(-1)=(0.00,1.00) magnitude=5.00 norm=25.00 conjugate=(3.00,-4.00)
```



## 17.5 随机数（Random Numbers）

原书：书页 231—233；PDF 第 244—246 页。

**原书 Rand_int（第 231—233 页）：**组合默认引擎与均匀整数分布。

```cpp
import std;
using namespace std;
class Rand_int {
public:
    Rand_int(int low, int high) : dist{low, high} {}
    int operator()() { return dist(re); }
    void seed(int s) { re.seed(s); }
private:
    default_random_engine re;
    uniform_int_distribution<> dist;
};
```

构造要求 low<=high。原例还先调用 `Rand_int rnd{1,10}; rnd();`。
直方图随后使用 `[0,9]` 抽样 200 次，种子对照使用 `[10,20]` 与 999。
下方 RandInt 保留这些任务；额外的 distribution.reset() 用于显式重设分布状态。

随机数用于测试、游戏、仿真和安全等领域。
用途不同，分布和随机质量要求也不同。
`<random>` 将生成器分为两个组件。

| 组件 | 责任 |
|---|---|
| 引擎（engine） | 产生随机或伪随机值序列，保存内部状态 |
| 分布（distribution） | 将引擎值映射为指定数学分布的结果 |

| 原书列出的分布 | 含义 |
|---|---|
| `uniform_int_distribution` | 闭区间内的整数等概率 |
| `normal_distribution` | 正态分布；由均值与标准差描述 |
| `exponential_distribution` | 非负指数分布；由正的率参数描述 |

**措辞更正：**指数分布并不表示“指数增长”。
正态与指数分布没有固定的有限上界。
不能将区间配置方式套用于所有分布。

原书先用类型别名给引擎与分布命名。
随后通过 lambda 将默认引擎和 `[1,6]` 均匀分布组合成骰子。
每次调用 `dist(eng)` 更新同一引擎的状态。

这套接口支持通用组合并兼顾运行效率，但学习门槛较高。
别名和 lambda 有助于说明各组件的职责。
捕获对象的寿命必须覆盖 lambda 的使用。

原书的 `Rand_int` 将引擎与分布封装在类内。
构造函数设置范围，调用运算符抽取一个整数。
`seed` 重设引擎状态，便于重现抽样过程。

下面保留原书的三项任务：骰子、抽样 200 次的直方图和重设种子。
直方图取 `[0,9]`，建立十个桶，逐次累加频数。
用星号表示频数，就能绘制文本形式的 ASCII 图。

C++ 标准库没有通用图形或 GUI 库。
图形功能可另选开源或商业库；本书只使用 ISO 标准设施。
小样本中，各桶的频数会波动，不要求相等。

固定种子有助于重复调试。
重设为相同种子可恢复同一实现中的初始引擎状态。
本例同时重设分布状态，避免状态缓存影响重复。

原书先打印 `[10,20]` 默认序列，再两次设置种子 `999`。
两次重设后的输出可在当前实现内复查。
不同种子不能保证每个位置都给出不同值。

| 随机性与可复查性 | 边界 |
|---|---|
| `default_random_engine` | 具体引擎类型由实现选择 |
| 明确的伪随机引擎 | 部分引擎序列由标准规定，但不是密码学保证 |
| 分布映射 | 不保证跨标准库生成相同样本序列 |
| `random_device` | 需检查本机实现；可能退回伪随机方式 |
| 安全用途 | 应采用符合任务要求的随机来源与安全设计 |

样本只检查是否在范围内，直方图只检查桶数和总频数。
输出中的星号和抽样序列均标为当前实现的结果。
本例不以具体序列、重复差异或统计质量作断言。

示例完整模块补充：C++23；不含模块导入：C++11。[独立源码](../examples/17_numerics/17_05_random_engines_seeding_and_histograms.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.5；书页 231—233。
// 重点：组合引擎与分布、重设种子，以及范围和总数的不变量。
#include <cassert>
import std;

class RandInt {
public:
    // low<=high 是分布构造前提，区间包含两端。
    RandInt(int low, int high) : distribution_{low, high} {}
    int operator()() { return distribution_(engine_); }
    // 重设状态用于可重复调试；新种子并不保证所有结果都不同。
    void seed(unsigned int value) { engine_.seed(value); distribution_.reset(); }
private:
    std::default_random_engine engine_{};
    std::uniform_int_distribution<int> distribution_;
};

void print_draws(RandInt& random)
{
    for (int index = 0; index < 10; ++index) {
        const int value = random();
        assert(value >= 10 && value <= 20);
        if (index != 0) std::cout << ' ';
        std::cout << value;
    }
    std::cout << '\n';
}

int main()
{
    using Engine = std::default_random_engine;
    using Distribution = std::uniform_int_distribution<int>;
    Engine engine{};
    Distribution distribution{1, 6};
    // 引用捕获使调用更新同一引擎；捕获对象须在 lambda 使用期间始终存活。
    auto die = [&engine, &distribution] { return distribution(engine); };
    const int roll = die();
    assert(roll >= 1 && roll <= 6);
    std::cout << "die in [1,6]=" << std::boolalpha << (roll >= 1 && roll <= 6) << '\n';
    constexpr int kMaximum = 9;
    RandInt random{0, kMaximum};
    std::vector<int> histogram(static_cast<std::size_t>(kMaximum + 1));
    for (int index = 0; index < 200; ++index) {
        const int value = random();
        assert(value >= 0 && value <= kMaximum);
        ++histogram[static_cast<std::size_t>(value)];
    }
    const int samples = std::accumulate(histogram.begin(), histogram.end(), 0);
    assert(samples == 200 && histogram.size() == 10);
    // 不断言具体桶频数、均匀程度或伪随机样本序列。
    std::cout << "implementation histogram: bins=" << histogram.size()
              << " samples=" << samples << '\n';
    for (std::size_t index = 0; index < histogram.size(); ++index) {
        std::cout << index << '\t';
        for (int count = 0; count < histogram[index]; ++count) std::cout << '*';
        std::cout << '\n';
    }
    RandInt repeatable{10, 20};
    std::cout << "implementation draws: default seed\n";
    print_draws(repeatable);
    repeatable.seed(999);
    std::cout << "implementation draws: seed 999\n";
    print_draws(repeatable);
    repeatable.seed(999);
    std::cout << "implementation draws: reset seed 999\n";
    print_draws(repeatable);
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
die in [1,6]=true
implementation histogram: bins=10 samples=200
0	********************
1	************************
2	******************************
3	******************************
4	**********************
5	************
6	*****************
7	**********
8	*********************
9	**************
implementation draws: default seed
11 15 10 12 10 18 12 12 20 18
implementation draws: seed 999
18 11 11 14 11 18 20 17 11 12
implementation draws: reset seed 999
18 11 11 14 11 18 20 17 11 12
```



## 17.6 数组数值运算（Vector Arithmetic）

原书：书页 233；PDF 第 246 页。

**原书数组函数（第 233 页）：**两个数组同长、每项除数非零，并至少有八项。

```cpp
import std;
using namespace std;
void f(valarray<double>& a1, valarray<double>& a2)
{
    valarray<double> a = a1 * 3.14 + a2 / a1;
    a2 += a1 * 3.14;
    a = abs(a);
    double d = a2[7];
}
```

a2 被修改，a1 保持不变。下方提供实际八项数据，并增加 slice 跨步对照。

§12.2 的 `vector` 是通用值容器。
它属于容器、迭代器和算法体系，没有内置数学向量运算。
可以另加这些运算，但通用设计会影响专用优化空间。

`<valarray>` 的 `valarray<T>` 更专注于数值数组。
它提供逐元素算术和常用数学函数，并允许专门优化。
这些设计取舍不保证 `valarray` 在每项任务中都比 `vector` 更快。

原书用 `a1*3.14+a2/a1` 计算数组表达式。
`a2+=a1*3.14` 修改数组，`abs(a)` 对各项取绝对值。
随后读取 `a2[7]`，因此输入至少需要八项。

| 操作条件 | 要求 |
|---|---|
| 两数组运算 | 长度相同 |
| 数组与标量运算 | 标量类型适合该重载，通常匹配元素类型 |
| 除法 | 每项除数满足运算要求，本例全部非零 |
| 下标 | 不越界，接口不提供自动范围检查 |
| 表达式结果 | 可以是代理或延迟表达式；要得到独立值，需将结果物化 |

数组运算针对各个元素，不是矩阵乘法或向量点积。
`valarray` 还提供跨步访问，支持多维计算的布局。
`slice` 的三个参数分别为起点、项数、步长。

本例将八个元素看作按行优先排列的 `2×4` 数组。
第二列对应一维下标 `1,5`，切片为 `slice{1,2,4}`。
复制出的切片是独立值，切片赋值则修改原数组。

示例完整模块补充：C++23；不含模块导入：C++11。[独立源码](../examples/17_numerics/17_06_valarray_elementwise_arithmetic_and_strides.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.6；书页 233。
// 重点：数值数组逐元素运算，物化结果和跨步访问。
#include <cassert>
import std;

int main()
{
    // 两数组同长且除数非零；这里保留原书的 3.14 运算与第八项读取。
    std::valarray<double> left{1, 2, 3, 4, 5, 6, 7, 8};
    std::valarray<double> right{2, 4, 6, 8, 10, 12, 14, 16};
    // 实现可采用表达式代理；显式物化为独立 valarray 值。
    std::valarray<double> result = left * 3.14 + right / left;
    right += left * 3.14;
    result = std::abs(result);
    const double eighth = right[7];
    assert(result.size() == 8 && std::abs(eighth - 41.12) < 1e-12);
    std::cout << std::fixed << std::setprecision(2) << "result:";
    for (std::size_t index = 0; index < result.size(); ++index) std::cout << ' ' << result[index];
    std::cout << "\neighth=" << eighth << '\n';
    // 按二维 2x4 行优先布局理解一维数组；取第二列的索引 1、5。
    const std::valarray<double> column = left[std::slice{1, 2, 4}];
    assert(column.size() == 2 && std::abs(column[0] - 2.0) < 1e-12);
    std::cout << "column=" << column[0] << ' ' << column[1] << '\n';
    // 切片赋值修改源数组，独立的 column 快照不随之改变。
    left[std::slice{1, 2, 4}] = 0.0;
    std::cout << "after slice assignment:";
    for (std::size_t index = 0; index < left.size(); ++index) std::cout << ' ' << left[index];
    std::cout << '\n';
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
result: 5.14 8.28 11.42 14.56 17.70 20.84 23.98 27.12
eighth=41.12
column=2.00 6.00
after slice assignment: 1.00 0.00 3.00 4.00 5.00 0.00 7.00 8.00
```



## 17.7 数值极限（Numeric Limits）

原书：书页 234；PDF 第 247 页。

**原书环境约束（第 234 页）：**这两项是程序要求，不是所有实现都满足的标准保证。

```cpp
import std;
using namespace std;
static_assert(numeric_limits<char>::is_signed, "unsigned characters!");
static_assert(100000 < numeric_limits<int>::max(), "small ints!");
```

不满足条件的实现必须拒绝该程序。
下方仅查询这两项，再检查其补充程序需要的较小范围；不能把查询当作原断言的等价替换。

`<limits>` 的 `numeric_limits<T>` 描述数值类型性质。
这些性质包括浮点指数范围、有效位数和最大有限值。
类型所占字节数应使用 `sizeof(T)`。

**接口区分：**原书把 `int` 的字节数也列为例子。
`numeric_limits` 没有字节数成员。
每个字节的位数由 `<climits>` 的 `CHAR_BIT` 表示。

| 常用成员 | 含义 |
|---|---|
| `is_specialized` | 是否具有特化的数值信息 |
| `is_signed`、`is_integer` | 是否有符号、是否为整数 |
| `min()` | 整数最小值；浮点最小正正规值 |
| `max()` | 最大有限值 |
| `lowest()` | 最低有限值；C++11 |
| `digits`、`digits10` | 基数有效位数、可保持的十进制有效位数 |
| `max_exponent` | 正规浮点数的基数指数上界信息 |
| `epsilon()` | 1 到下一个可表示值的间隔 |
| `has_infinity`、`has_quiet_NaN` | 是否支持相应特殊值 |

原书用两个 `static_assert` 声明环境要求。
一项要求普通 `char` 有符号，另一项要求 `int` 上界超过十万。
前者由实现选择；标准也不保证所有 `int` 都达到后者。

`is_signed` 本身是可用于常量表达式的成员。
C++11 起，`max()` 等函数也可在编译期求值。
断言应检查程序所需的条件，不能借此证明程序可移植。

可为自定义数值类型提供 `numeric_limits` 特化。
特化必须符合类型的实际数值性质，也须满足标准对用户特化的要求。
仅声明一个类，不会自动得到有效的数值极限。

本例查询原书的两项条件，再断言标准保证的小范围。
选择类型还要检查计算中间值，而不只检查输入。
`epsilon()` 不能直接用作所有算法的固定误差界限。

示例完整模块补充：C++23；不含模块导入：C++11。[独立源码](../examples/17_numerics/17_07_numeric_limits_and_compile_time_requirements.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.7；书页 234。
// 重点：类型性质和环境要求；字节数需用 sizeof 而非 numeric_limits。
#include <cassert>
#include <climits>
import std;

int main()
{
    // 原书要求有符号 char 和较大 int；先查询，不把实现选择当成保证。
    constexpr bool signed_char = std::numeric_limits<char>::is_signed;
    constexpr bool large_int = std::numeric_limits<int>::max() > 100000;
    static_assert(std::numeric_limits<int>::max() >= 32767, "required int range");
    // max 是 constexpr，可把程序的确切范围要求变成编译期检查。
    static_assert(std::numeric_limits<int>::max() >= 10000, "input range required");
    const bool normal_positive = std::numeric_limits<double>::min() > 0.0;
    const bool lowest_negative = std::numeric_limits<double>::lowest() < 0.0;
    assert(normal_positive && lowest_negative);
    std::cout << std::boolalpha << "implementation char signed=" << signed_char
              << " int above 100000=" << large_int << '\n';
    std::cout << "implementation int bytes=" << sizeof(int) << " bits per byte=" << CHAR_BIT << '\n';
    std::cout << "double min positive=" << normal_positive
              << " lowest negative=" << lowest_negative << '\n';
    // epsilon 只描述 1 附近的间隔，不是所有运算的误差上界。
    std::cout << std::scientific << std::setprecision(6)
              << "implementation double digits=" << std::numeric_limits<double>::digits
              << " max exponent=" << std::numeric_limits<double>::max_exponent
              << " epsilon=" << std::numeric_limits<double>::epsilon() << '\n';
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
implementation char signed=true int above 100000=true
implementation int bytes=4 bits per byte=8
double min positive=true lowest negative=true
implementation double digits=53 max exponent=1024 epsilon=2.220446e-16
```



## 17.8 类型别名（Type Aliases）

原书：书页 234；PDF 第 247 页。

`int`、`long long` 等基本类型的具体宽度由实现选择。
标准规定最小范围，但不同实现仍可能选择不同宽度。
需要说明整数宽度时，优先使用标准类型别名。

**头文件更正：**原书写成 `<stdint>` 和 `<stddef>`。
C++ 中应使用 `<cstdint>`、`<cstddef>`，名称置于 `std`。
C 兼容头文件分别是 `<stdint.h>`、`<stddef.h>`。

| 别名 | 目的与条件 |
|---|---|
| `std::int32_t` | 恰好 32 位的有符号整数；实现存在合适类型时提供 |
| `std::uint_least64_t` | 至少 64 位的无符号整数；不保证恰为 64 位 |
| `std::size_t` | `sizeof` 结果的无符号整数类型；`<cstddef>` |
| `std::ptrdiff_t` | 同一数组内指针相减的有符号结果类型；`<cstddef>` |

`_t` 后缀来自 C 的历史命名习惯，用于表明类型别名。
别名没有创建新类型，仍然遵守被别名类型的转换规则。
精确位宽与最低位宽要求不同，不能相互替代。

精确宽度类型是可选的，示例按 `INT32_MAX` 检查可用性。
大小和下标常用 `size_t`，但逆向差值需要有符号类型。
不同数组的指针不能以相减计算距离。

即使同一数组，指针差值仍需由 `ptrdiff_t` 表示。
类型名称本身也不能保证业务运算不溢出。
本例只处理短数组和范围明确的计数。

示例完整模块补充：C++23；不含模块导入：C++11。[独立源码](../examples/17_numerics/17_08_integer_width_size_and_pointer_difference_aliases.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.8；书页 234。
// 重点：精确宽度、至少宽度、对象大小和同数组指针差。
#include <cassert>
#include <cstdint> // INT32_MAX 用于判断精确宽度类型；宏不会由 std 模块导出。
import std;

int main()
{
    // 至少宽度类型有标准要求，不假定它恰为 64 位。
    std::uint_least64_t counter = 100000;
    static_assert(std::numeric_limits<std::uint_least64_t>::digits >= 64,
                  "at least 64 value bits required");
    const int values[]{10, 20, 30, 40};
    // sizeof 的结果类型是 size_t；这里把字节数换算为元素数。
    const std::size_t count = sizeof(values) / sizeof(values[0]);
    // 两指针属于同一数组，差值含符号；结果须能由 ptrdiff_t 表示。
    const std::ptrdiff_t distance = (values + 1) - (values + 3);
    assert(count == 4 && distance == -2 && counter == 100000);
    std::cout << "count=" << count << " backward distance=" << distance
              << " counter=" << counter << '\n';
    // 精确宽度别名是可选的；宏与别名由同一头文件提供。
#ifdef INT32_MAX
    const std::int32_t packet_id = 123;
    static_assert(std::numeric_limits<std::int32_t>::digits == 31, "32-bit signed type");
    std::cout << "int32_t available: id=" << packet_id << '\n';
#else
    std::cout << "int32_t unavailable in this implementation\n";
#endif
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
count=4 backward distance=-2 counter=100000
int32_t available: id=123
```



## 17.9 数学常量（Mathematical Constants）

原书：书页 234—235；PDF 第 247—248 页。

C++20 的 `<numbers>` 提供常见数学常量。
常量位于 `std::numbers`，有指定类型的变量模板和短名称两种形式。
例如 `pi_v<T>` 指定类型，`pi` 相当于 `pi_v<double>`。

| 原书常量 | 含义；每项都有对应的 `_v<T>` 名称 |
|---|---|
| `e` | 欧拉数，自然对数的底 |
| `log2e` | `log₂(e)` |
| `log10e` | `log₁₀(e)` |
| `pi` | 圆周率 |
| `inv_pi` | `1/π` |
| `inv_sqrtpi` | `1/√π` |
| `ln2` | `ln(2)` |
| `ln10` | `ln(10)` |
| `sqrt2` | `√2` |
| `sqrt3` | `√3` |
| `inv_sqrt3` | `1/√3` |
| `egamma` | 欧拉–马歇罗尼常数 |
| `phi` | 黄金比例 `(1+√5)/2` |

原书用单精度半径对照两种圆面积表达式。
`pi*r*r` 使用双精度常量，乘法中的半径提升为 `double`。
`pi_v<float>*r*r` 使用单精度表达式。

提高打印精度，可以显示两者的差异。
物理计算中可能积累精度差异，图形与 AI 计算也关注较小的数值表示。
应根据任务选择精度，不能只看常量的小数位数。

标准为三种浮点类型提供这些变量模板的常量。
不能像使用浮点类型那样直接使用 `pi_v<int>`。
自定义类型需要遵守变量模板特化的标准条件。

原书随后定义 `tau_v<T> = 2*pi_v<T>`。
再定义一个 `double` 类型的短名称，便于常规使用。
领域常量可以用同样方式扩充，放在自己的命名空间。

示例完整模块补充：C++23；不含模块导入：C++20。[独立源码](../examples/17_numerics/17_09_cpp20_typed_math_constants_and_tau.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §17.9；书页 234—235。
// 重点：数学常量类型影响表达式精度，变量模板可以扩充常量。
#include <cassert>
import std;

// 常量与类型参数绑定；不向 std 命名空间添加自己的常量。
template<typename T>
constexpr T tau_v = T{2} * std::numbers::pi_v<T>;
constexpr double kTau = tau_v<double>;

int main()
{
    const float radius = 1.25F;
    // pi 的类型是 double，因此浮点半径在乘法中提升为 double。
    const double wide_area = std::numbers::pi * radius * radius;
    const float narrow_area = std::numbers::pi_v<float> * radius * radius;
    static_assert(std::is_same_v<decltype(std::numbers::pi), const double>);
    static_assert(std::is_same_v<decltype(std::numbers::pi_v<float>), const float>);
    assert(std::abs(wide_area - static_cast<double>(narrow_area)) < 1e-5);
    std::cout << std::setprecision(16) << "double area=" << wide_area
              << " float area=" << narrow_area << '\n';
    // 两种名称都在 std::numbers，下面完整展示原书的常量清单。
    using namespace std::numbers;
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "e=" << e << " log2e=" << log2e << " log10e=" << log10e << '\n';
    std::cout << "pi=" << pi << " inv_pi=" << inv_pi << " inv_sqrtpi=" << inv_sqrtpi << '\n';
    std::cout << "ln2=" << ln2 << " ln10=" << ln10 << " sqrt2=" << sqrt2 << '\n';
    std::cout << "sqrt3=" << sqrt3 << " inv_sqrt3=" << inv_sqrt3
              << " egamma=" << egamma << " phi=" << phi << '\n';
    std::cout << "tau=" << kTau << " tau<float>=" << tau_v<float> << '\n';
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
double area=4.908738521234052 float area=4.908738613128662
e=2.718282 log2e=1.442695 log10e=0.434294
pi=3.141593 inv_pi=0.318310 inv_sqrtpi=0.564190
ln2=0.693147 ln10=2.302585 sqrt2=1.414214
sqrt3=1.732051 inv_sqrt3=0.577350 egamma=0.577216 phi=1.618034
tau=6.283185 tau<float>=6.283185
```



## 17.10 建议（Advice）

原书：书页 235；PDF 第 248 页。

以下保留原书全部 12 条建议，并保持原顺序。

1. 数值问题常有细微条件。
   数学方面没有把握时，请教专家、做实验，或两者结合（§17.1）。
2. 严肃的数值计算应使用库，不要只依靠语言本身的基础设施（§17.1）。
3. 根据序列计算结果前，先考虑标准数值算法（§17.3）。
   包括 `accumulate`、`inner_product`、`partial_sum`、`adjacent_difference`。
4. 数据量较大时，尝试并行和向量化算法，并验证收益（§17.3.1）。
5. 用 `std::complex` 做复数算术（§17.4）。
6. 将引擎与分布组合为随机数生成器（§17.5）。
7. 检查随机数的随机性是否满足任务要求（§17.5）。
8. 避免使用 C 标准库的 `rand()`；其随机质量可能不足（§17.5）。
9. 数值效率比运算方式和元素类型的灵活性更关键时，考虑 `valarray`（§17.6）。
10. 通过 `numeric_limits` 获取数值类型性质（§17.7）。
11. 用 `numeric_limits` 检查所选类型是否满足用途（§17.7）。
12. 需要明确整数宽度时，使用对应类型别名（§17.8）。

**原书措辞更正：**第 8 条出现 “isn't insufficiently random” 双重否定。
这里依据前半句“不要使用 `rand()`”表达其建议。
标准伪随机引擎也不能自动满足密码学用途。

下面以整数别名和类型范围约束计算，再调用标准数值与复数库。
整数结果采用精确检查，浮点结果根据本例的数值尺度使用容差。
示例不替代数学分析或随机质量评估。

示例完整模块补充：C++23；不含模块导入：C++11。[独立源码](../examples/17_numerics/17_10_range_checks_and_library_computation.cpp)

```cpp
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.10；书页 235。
// 重点：范围检查和标准数值设施，浮点误差需要独立的判断依据。
#include <cassert>
import std;

int main()
{
    // 类型别名表达所需范围；还要检查类型能否容纳本例的中间结果。
    using Total = std::int_least64_t;
    static_assert(std::numeric_limits<Total>::max() >= 300, "sum range required");
    const std::vector<Total> samples{100, 100, 100};
    const Total total = std::accumulate(samples.begin(), samples.end(), Total{0});
    // 标准复数库承担模长计算，不自行重写实部、虚部运算。
    const std::complex<double> displacement{3.0, 4.0};
    const double length = std::abs(displacement);
    assert(total == 300 && std::abs(length - 5.0) < 1e-12);
    std::cout << "total=" << total << " magnitude=" << length << '\n';
}
```

实际输出（浮点末位和实现相关部分以当前标准库为准）：

```text
total=300 magnitude=5
```



## 编译与验证

在本目录所属的 `a-tour-of-cpp-3rd-edition` 根目录执行。
构建产物放入被 Git 忽略的任务目录。

```bash
set -e
mkdir -p .agents/third-edition/build/group_8
for source in examples/17_numerics/*.cpp; do
    clang++ -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror \
        -UNDEBUG -pthread -fexperimental-library "$source" \
        -o ".agents/third-edition/build/group_8/$(basename "$source" .cpp)"
    ".agents/third-edition/build/group_8/$(basename "$source" .cpp)"
done
```

实际模块工具链：LLVM 20.1.8、SDK26.5、arm64 macOS、libc++；头文件兼容验证使用 Apple Clang 21。
已逐个严格编译并运行 11 个主程序，并检查声明的最低标准。
断言开启；程序均以退出码 0 结束。

| 当前未执行接口 | 原因与支持条件 |
|---|---|
| 三种特殊数学函数 | libc++ 缺少组件；需 C++17 功能宏支持 |
| 四种带策略的 scan | libc++ 缺少重载；标准库完整实现这些重载时，启用示例配置宏 |

`reduce`、`transform_reduce` 的实际策略调用已经执行。
它们在此工具链需 `-fexperimental-library`。
本地结果仅覆盖已执行的分支，扫描的并行分支仍未验证。

浮点结果、类型大小、随机直方图和抽样序列可能因实现变化。
没有以耗时、线程次序、浮点精确相等或随机序列作断言。

参考接口：[数值库](https://en.cppreference.com/w/cpp/numeric)、
[随机数库](https://en.cppreference.com/w/cpp/numeric/random)、
[数学常量](https://en.cppreference.com/w/cpp/numeric/constants)。
