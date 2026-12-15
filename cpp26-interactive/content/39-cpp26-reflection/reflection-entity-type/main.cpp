#include <iostream>
#include <meta>

int main() {
    const int value{7};
    // 先取得变量的声明类型，再拼接成一个可修改的值类型。
    constexpr auto declared = std::meta::type_of(^^value);
    constexpr auto plain = std::meta::remove_const(declared);
    using Copy = [:plain:];
    Copy copy = value;
    ++copy;

    constexpr bool qualified = declared == ^^const int;
    constexpr bool cleaned = plain == ^^int;
    std::cout << std::boolalpha << qualified << ' ' << cleaned << ' ' << copy << '\n';
}
