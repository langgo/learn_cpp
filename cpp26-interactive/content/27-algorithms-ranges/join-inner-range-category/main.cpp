#include <array>
#include <iostream>
#include <ranges>

int main() {
    const std::array groups{std::array{2, 4}, std::array{6, 8}};
    // 引用让展平视图直接遍历仍存活的原组。
    auto rows = groups | std::views::transform([](const auto &group) -> const auto & {
                    return group;
                });
    auto flat = rows | std::views::join;
    std::cout << std::boolalpha << std::ranges::forward_range<decltype(flat)> << '\n';
    for (int value : flat) {
        std::cout << value << '\n';
    }
}
