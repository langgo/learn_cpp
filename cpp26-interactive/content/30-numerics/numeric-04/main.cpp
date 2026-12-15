#include <iostream>
#include <complex>

int main() {
    // 复数乘法同时计算两个分量，通过 real 和 imag 读取结果。
    std::complex<double> first{1, 2};
    std::complex<double> second{3, -1};
    auto product = first * second;
    std::cout << product.real() << " " << product.imag() << "\n";
}
