#include <iostream>
#include <sstream>
#include <string_view>

int main() {
    char bytes[]{'A', 'B', 'C', 'D'};
    const std::string_view header{bytes, 3};
    // 只用这段视图初始化流里的字符串。
    const auto mode = std::ios::out;
    std::ostringstream record(header, mode);
    bytes[1] = 'X';
    record << '!';
    std::cout << record.str() << '\n';
}
