#include <iostream>
#include <meta>
#include <type_traits>

using Count = int;

int main() {
    // 别名有自己的声明身份，跟随它仍可得到相同的目标类型。
    constexpr auto alias = ^^Count;
    constexpr bool same_reflection = alias == ^^int;
    constexpr bool same_target = std::meta::dealias(alias) == ^^int;
    std::cout << std::boolalpha << same_reflection << ' ' << same_target << ' '
              << std::is_same_v<Count, int> << '\n';
}
