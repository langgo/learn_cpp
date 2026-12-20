#include <iostream>

int main() {
    int decimal{42};
    int octal{052};
    int hexadecimal{0x2A};
    int binary{0b10'1010};
    // 默认输出仍为十进制，输入写法不永久附着在值上。
    std::cout << decimal << " " << octal << " " << hexadecimal << " " << binary << "\n";
    std::cout << 1'000 << "\n";
}
