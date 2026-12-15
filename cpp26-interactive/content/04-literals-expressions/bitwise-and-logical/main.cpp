#include <iostream>

int main() {
    unsigned int left = 5U;
    unsigned int right = 3U;
    // 位运算检查各位，逻辑与检查两个值是否为真。
    std::cout << "and: " << (left & right) << '\n';
    std::cout << "xor: " << (left ^ right) << '\n';
    std::cout << "shift: " << (left >> 1U) << '\n';
    std::cout << "logical: " << std::boolalpha << (left && right) << '\n';
}
