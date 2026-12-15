#include <iostream>
#include <climits>
#include <limits>

int main() {
    // sizeof 的单位是 C++ 字节；CHAR_BIT 给出每个字节的位数。
    std::cout << "char bytes: " << sizeof(char) << "\n";
    std::cout << "bits per byte: " << CHAR_BIT << "\n";
    std::cout << "int bytes: " << sizeof(int) << "\n";
    // digits 不含符号位，也不含可能存在的填充位。
    std::cout << "int value bits: " << std::numeric_limits<int>::digits << "\n";
}
