#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> values{1, 2, 3, 4};
    auto above_two = [](int value) {
        return value > 2;
    };
    auto square = [](int value) {
        return value * value;
    };
    // 第一条链筛选原值，第二条链筛选平方后的值。
    auto selected_then_squared =
        values | std::views::filter(above_two) | std::views::transform(square);
    auto squared_then_selected =
        values | std::views::transform(square) | std::views::filter(above_two);
    for (int value : selected_then_squared)
        std::cout << value << " ";
    std::cout << "\n";
    for (int value : squared_then_selected)
        std::cout << value << " ";
    std::cout << "\n";
}
