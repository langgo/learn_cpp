#include <iostream>
#include <string_view>

constexpr std::string_view make_message(int width) {
    return width > 0 ? "buffer needs eight slots" : "width must be positive";
}

int main() {
    constexpr int width{8};
    // 断言失败时，编译器读取常量消息对象提供的字符。
    static_assert(width >= 8, make_message(width));
    std::cout << width << '\n';
}
