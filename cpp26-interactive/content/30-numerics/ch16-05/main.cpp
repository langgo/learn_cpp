#include <iostream>
#include <bit>

int main() {
    // 使用无符号类型满足接口要求；二进制 1010 有两个置位。
    unsigned int value{10};
    std::cout << std::popcount(value) << " " << std::bit_width(value) << "\n";
}
