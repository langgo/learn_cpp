#include <iostream>
#include <string_view>
#include <text_encoding>

int main() {
    // 分别观察注册编号和原始标签。
    constexpr std::string_view label = "u_t-f.0008";
    const std::text_encoding encoding(label);
    const bool utf8 = encoding.mib() == std::text_encoding::id::UTF8;
    std::cout << std::boolalpha << utf8 << ' ' << encoding.name() << '\n';
}
