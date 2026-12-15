#include <iostream>
#include <sstream>

int main() {
    std::istringstream input("bad\xA1"
                             "OK");
    const char delimiter = '\xA1';
    // C++26 让 char 分隔符先按流的字符 traits 转换。
    input.ignore(8, delimiter);
    const auto consumed = input.gcount();
    const auto next = input.peek();
    std::cout << consumed << ' ';
    if (next == std::char_traits<char>::eof())
        std::cout << "EOF\n";
    else
        std::cout << std::char_traits<char>::to_char_type(next) << '\n';
}
