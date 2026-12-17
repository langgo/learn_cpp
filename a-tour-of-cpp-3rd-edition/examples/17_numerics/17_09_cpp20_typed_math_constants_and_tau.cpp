/*
文件：examples/17_numerics/17_09_cpp20_typed_math_constants_and_tau.cpp
示例：选择不同精度的数学常量，并定义两倍圆周率 tau
作用：用 double 的 pi 和 float 的 pi_v 分别计算半径 1.25 的面积，显示常量清单，再输出自定义两倍圆周率。
知识点：
  - numbers::pi 使用 double，pi_v<T> 可以选择 float、double 或 long double。
  - 常量用什么类型，会影响参与运算的值如何转换，以及计算精度。
  - 可以在自己的命名空间定义 constexpr 常量模板；多打印几位不提高已有值的精度。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §17.9；书页 234—235。
  重点：数学常量类型影响表达式精度，变量模板可以扩充常量。
*/

#include <cassert>

import std;

// 常量与类型参数绑定；不向 std 命名空间添加自己的常量。
// 必须能使用 pi_v<T>，并能在编译时用 T{2} * pi_v<T> 初始化 T。
// 标准提供 float、double、long double；为其他类型添加特化时要遵守标准要求。
template<typename T>
constexpr T tau_v = T{2} * std::numbers::pi_v<T>;
constexpr double kTau = tau_v<double>;

int main()
{
    const float radius = 1.25F;

    // pi 的类型是 double，因此浮点半径在乘法中提升为 double。
    const double wide_area = std::numbers::pi * radius * radius;

    // 这里的常量和两次出现的 radius 均为 float；结果之后再转为 double 也不能恢复此阶段的精度。
    const float narrow_area = std::numbers::pi_v<float> * radius * radius;

    static_assert(std::is_same_v<decltype(std::numbers::pi), const double>);
    static_assert(std::is_same_v<decltype(std::numbers::pi_v<float>), const float>);
    assert(std::abs(wide_area - static_cast<double>(narrow_area)) < 1e-5);

    // 多显示几位可以观察已存储值的差异，但不会把单精度结果重新计算成双精度。
    std::cout << std::setprecision(16) << "double area=" << wide_area
              << " float area=" << narrow_area << '\n';

    // pi 和 pi_v 都在 std::numbers，下面完整展示原书的常量清单。
    using namespace std::numbers;

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "e=" << e << " log2e=" << log2e << " log10e=" << log10e << '\n';
    std::cout << "pi=" << pi << " inv_pi=" << inv_pi << " inv_sqrtpi=" << inv_sqrtpi << '\n';
    std::cout << "ln2=" << ln2 << " ln10=" << ln10 << " sqrt2=" << sqrt2 << '\n';
    std::cout << "sqrt3=" << sqrt3 << " inv_sqrt3=" << inv_sqrt3
              << " egamma=" << egamma << " phi=" << phi << '\n';
    std::cout << "tau=" << kTau << " tau<float>=" << tau_v<float> << '\n';
}
