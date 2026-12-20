#include <iostream>
#include <sstream>

int main() {
    std::istringstream formatted{" A"};
    std::istringstream unformatted{" A"};
    char first{};
    char second{};
    if (!(formatted >> first) || !unformatted.get(second)) {
        return 1;
    }
    // 默认格式化字符提取跳过空白，get 直接读取下一个字符。
    std::cout << first << ' ' << std::boolalpha << (second == ' ') << '\n';
}
