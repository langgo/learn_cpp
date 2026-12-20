#include <iostream>
#include <ranges>
#include <vector>

void print(auto &range) {
    for (int value : range) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

int main() {
    std::vector<int> values{1, 2, 3, 4, 5, 6};
    auto even = [](int value) {
        return value % 2 == 0;
    };
    auto filtered_then_taken = values | std::views::filter(even) | std::views::take(2);
    auto taken_then_filtered = values | std::views::take(2) | std::views::filter(even);
    print(filtered_then_taken);
    print(taken_then_filtered);

    // 无界 iota 必须在实际遍历链上提供可到达的终止条件。
    auto first_even =
        std::views::iota(0) | std::views::filter(even) | std::views::take(3);
    print(first_even);
}
