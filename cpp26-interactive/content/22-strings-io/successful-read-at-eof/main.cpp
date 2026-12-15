#include <iostream>
#include <sstream>

int main() {
    std::istringstream input{"42"};
    int value{};
    input >> value;
    // 本次整数已完整提取，遇到末尾只设置 eofbit。
    std::cout << std::boolalpha << "first: " << value << " eof=" << input.eof()
              << " fail=" << input.fail() << " good=" << input.good()
              << " usable=" << static_cast<bool>(input) << '\n';
    int next{};
    input >> next;
    // 这次没有提取到新整数，不能把 next 当作成功输入使用。
    std::cout << "second: eof=" << input.eof() << " fail=" << input.fail()
              << " usable=" << static_cast<bool>(input) << '\n';
}
