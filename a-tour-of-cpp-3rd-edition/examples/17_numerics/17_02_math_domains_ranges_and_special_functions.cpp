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
