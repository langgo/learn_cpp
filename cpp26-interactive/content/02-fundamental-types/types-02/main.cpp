#include <iostream>
#include <type_traits>
#include <limits>

int main() {
    signed char signed_value{-1};
    unsigned char unsigned_value{1};
    // 一元加号先进行整数提升，避免按字符输出这两个值。
    std::cout << +signed_value << " " << +unsigned_value << "\n";
    std::cout << std::boolalpha << (!std::is_same_v<char, signed char>) << " "
              << (!std::is_same_v<char, unsigned char>) << "\n";
    // plain char 的有无符号性属于实现差异。
    std::cout << "char signed: " << std::numeric_limits<char>::is_signed << "\n";
}
