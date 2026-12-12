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
