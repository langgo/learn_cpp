#include <bitset>
#include <iostream>
#include <string>
#include <string_view>

template <class View> std::bitset<4> decode(View field) {
    if constexpr (requires { std::bitset<4>{field}; }) {
        // 新构造保留视图的界限。
        std::cout << "view\n";
        return std::bitset<4>{field};
    } else {
        std::cout << "compat string\n";
        return std::bitset<4>{std::string(field)};
    }
}

int main() {
    constexpr std::string_view packet = "101110";
    constexpr auto field = packet.substr(1, 3);
    const auto bounded = decode(field);
    const std::bitset<4> pointer{field.data()};
    std::cout << bounded << ' ' << pointer << '\n';
}
