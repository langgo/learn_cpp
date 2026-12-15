/*
文件：examples/17_numerics/17_02_math_domains_ranges_and_special_functions.cpp
示例：调用数学函数，检查输入不合法和结果太大时的报错
作用：计算取整、平方根、三角及对数函数，再触发负数平方根和幂溢出；按库支持情况显示特殊数学函数。
知识点：
  - 传入 float 还是 double 会影响计算精度；设置输出小数位数只改变显示。
  - 输入超出函数允许范围或结果太大时，按 math_errhandling 检查 errno 或浮点错误标志。
  - 特殊数学函数从 C++17 提供，但要先用功能宏确认当前标准库实现了它们。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §17.2；书页 228。
  重点：选择数学函数和参数精度，检查输入不合法或结果超出范围时怎样报错。
*/

#include <cassert>
#include <cerrno>
#include <cfenv>
#include <cmath>
#include <version>

import std;

int main()
{
    // 传入 double 时用对应的 double 重载；多打印几位小数不会提高计算精度。
    const double root = std::sqrt(2.0);

    assert(std::abs(root * root - 2.0) < 1e-12);

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "abs=" << std::abs(-1.2) << " ceil=" << std::ceil(-1.2)
              << " floor=" << std::floor(-1.2) << " sqrt=" << root << '\n';

    // 三角函数的角度按弧度计算；反三角函数只返回规定区间内的一个结果，称为主值。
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

    // 实数 sqrt 不能对负数求平方根；这里检查定义域错误，不假定返回值有固定的 NaN 写法。
    const double domain_result = call_sqrt(-1.0);
    static_cast<void>(domain_result);

    // 先看 math_errhandling 支持哪种报错方式，不假定每个库都会设置 errno。
    const bool domain_reported = ((math_errhandling & MATH_ERRNO) && errno == EDOM)
        || ((math_errhandling & MATH_ERREXCEPT) && std::fetestexcept(FE_INVALID));
    assert(domain_reported);

    errno = 0;
    std::feclearexcept(FE_ALL_EXCEPT);

    // 最大有限 double 的平方太大；这里只检查溢出报告，不检查返回值的具体形式。
    const double range_result = call_pow(std::numeric_limits<double>::max(), 2.0);
    static_cast<void>(range_result);

    // 上一轮的 errno 与浮点异常标志已清零，所以这里只查询这次幂运算的错误状态。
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
