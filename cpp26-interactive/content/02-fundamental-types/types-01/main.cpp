#include <iostream>

int main() {
    char letter{'A'};
    const char text[]{"A"};
    // 字符串字面量额外保存一个终止零，字符字面量没有这个元素。
    std::cout << sizeof(letter) << " " << sizeof(text) << "\n";
    std::cout << std::boolalpha << (text[0] == letter) << " " << (text[1] == '\0')
              << "\n";
}
