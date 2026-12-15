#include <array>
#include <iostream>
#include <ranges>

int main() {
    constexpr std::array rows{9, 4, 1};
    // 让起点与终点使用相同的整数类型。
    const auto offsets = std::views::indices(rows.size());
    const char *separator = "";
    for (auto index : offsets) {
        std::cout << separator << index << ':' << rows[index];
        separator = " ";
    }
    std::cout << '\n';
}
