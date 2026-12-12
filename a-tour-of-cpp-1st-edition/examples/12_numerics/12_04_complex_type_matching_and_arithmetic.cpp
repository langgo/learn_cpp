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
