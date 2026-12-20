#include <cmath>
#include <complex>
#include <iostream>

int main() {
    using namespace std::complex_literals;
    // abs 是模长，norm 是模长平方，两者不能互换。
    const std::complex<double> value = 3.0 + 4.0i;
    std::cout << std::abs(value) << ' ' << std::norm(value) << '\n';
    auto conjugate = std::conj(value);
    std::cout << conjugate.real() << ' ' << conjugate.imag() << '\n';
    auto rebuilt = std::polar(std::abs(value), std::arg(value));
    std::cout << std::boolalpha << (std::abs(rebuilt - value) < 1e-12) << '\n';
}
