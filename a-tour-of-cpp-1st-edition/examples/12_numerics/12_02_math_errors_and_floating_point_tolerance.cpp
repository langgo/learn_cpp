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
