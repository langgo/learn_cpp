#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    std::string text{"cat"};
    text[0] = 'C';
    std::cout << text << '\n';
    // C++11 起 string 的 operator[] 在 size() 位置可读取零字符。
    std::cout << std::boolalpha << (text[text.size()] == '\0') << '\n';
    try {
        std::cout << text.at(text.size()) << '\n';
    } catch (const std::out_of_range &) {
        std::cout << "out_of_range\n";
    }
}
