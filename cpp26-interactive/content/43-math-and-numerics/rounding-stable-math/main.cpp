#include <cmath>
#include <iostream>

void print_rounding(double value) {
    std::cout << value << ' ' << std::floor(value) << ' ' << std::ceil(value) << ' '
              << std::trunc(value) << ' ' << std::round(value) << '\n';
}

int main() {
    print_rounding(-1.7);
    print_rounding(-1.5);
    print_rounding(1.5);
    print_rounding(1.7);
    const double large = 1e308;
    const double naive = std::sqrt(large * large + large * large);
    const double stable = std::hypot(large, large);
    // hypot 避免直接平方造成的不必要上溢。
    std::cout << std::boolalpha << std::isinf(naive) << ' ' << std::isfinite(stable)
              << '\n';
}
