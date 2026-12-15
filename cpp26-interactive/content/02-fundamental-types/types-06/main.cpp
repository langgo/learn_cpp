#include <iostream>
#include <limits>

int main() {
    float small{0.5F};
    double ordinary{0.5};
    long double extended{0.5L};
    // 这三个值在常见二进制实现中均可精确表示。
    std::cout << small << " " << ordinary << " " << extended << "\n";
    // digits10 是十进制往返不变的有效数字数，不是小数位数。
    std::cout << "digits10: " << std::numeric_limits<float>::digits10 << " "
              << std::numeric_limits<double>::digits10 << " "
              << std::numeric_limits<long double>::digits10 << "\n";
    std::cout << "max_digits10: " << std::numeric_limits<double>::max_digits10 << "\n";
}
