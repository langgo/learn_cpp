/*
文件：examples/17_numerics/17_04_complex_precision_and_principal_values.cpp
示例：复数精度转换、主值平方根与倒数平方
作用：把单精度复数提升后参与双精度运算，修改另一复数，计算非零复数倒数的平方，并展示模长、模长平方和共轭。
知识点：
  - C++23 的复数算术模板通常要求双方使用相同的 float、double 或 long double 类型。
  - 算完后再用更高精度保存，不能找回之前已经丢掉的精度。
  - 复数 sqrt 返回规定的主值；abs 返回模长，也就是到原点的距离，norm 返回这个距离的平方。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §17.4；书页 230—231。
  重点：复数标量类型匹配、主值平方根、复合赋值和倒数的幂。
*/

#include <cassert>

import std;

int main()
{
    std::complex<float> narrow{1.0F, 2.0F};
    std::complex<double> wide{3.0, 4.0};

    // C++23 运算模板通常要求类型一致，先提升精度，再与复数平方根相加。
    const std::complex<double> converted{narrow};

    // 加法和平方根先用 double 算，随后才保存为 long double；前面的结果不会重新计算。
    const std::complex<long double> extended{converted + std::sqrt(wide)};

    // 标量类型也要匹配精度；这里保留原书的三倍增量计算。
    wide += converted * 3.0;

    // 非零复数才能作分母；1.0F 匹配 complex<float>。
    narrow = std::pow(1.0F / narrow, 2);

    // 负实数在复数域有平方根；标准函数选择主值分支，实数 sqrt 不接受负数的限制在这里不适用。
    const auto root = std::sqrt(std::complex<double>{-1.0, 0.0});

    assert(std::abs(root * root + std::complex<double>{1.0, 0.0}) < 1e-12);
    assert(std::abs(wide - std::complex<double>{6.0, 10.0}) < 1e-12);

    // float 结果允许更大的误差，不能把 double 示例的允许误差直接套过来。
    assert(std::abs(narrow - std::complex<float>{-0.12F, -0.16F}) < 1e-6F);

    // abs 返回到原点的距离；conj 把虚部反号，norm 返回距离的平方。
    const std::complex<double> point{3.0, 4.0};

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "extended=" << extended << " adjusted=" << wide
              << " inverse square=" << narrow << '\n';
    std::cout << "sqrt(-1)=" << root << " magnitude=" << std::abs(point)
              << " norm=" << std::norm(point) << " conjugate=" << std::conj(point) << '\n';
}
