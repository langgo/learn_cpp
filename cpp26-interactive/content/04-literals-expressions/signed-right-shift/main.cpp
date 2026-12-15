#include <iostream>

int main() {
    const int value = -9;
    std::cout << value / 4 << ' ' << value % 4 << '\n';
    // C++20 的负数右移向下取整，掩码保留补码中的低两位。
    std::cout << (value >> 2) << ' ' << (value & 3) << '\n';
}
