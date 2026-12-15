#include <iostream>

int main() {
    int value = 12;
    bool above_zero = 0 < value;
    // 在连写的第二次比较里，第一次的真假会转成整数。
    int first_result = above_zero;
    std::cout << std::boolalpha;
    std::cout << "grouped: " << (first_result < 10) << '\n';
    std::cout << "range: " << (above_zero && value < 10) << '\n';
}
