#include <algorithm>
#include <concepts>
#include <iostream>
#include <ranges>
#include <vector>

template <class R>
concept SortableRange = requires(R &range) { std::ranges::sort(range); };

int main() {
    std::vector<int> values{3, 1, 2};
    auto filtered = values | std::views::filter([](int value) {
                        return value > 0;
                    });
    auto transformed = values | std::views::transform([](int value) {
                           return value * 2;
                       });
    // 能遍历只说明它是 range；sort 还需要随机访问和可写、可交换元素。
    std::cout << std::boolalpha << SortableRange<decltype(values)> << ' '
              << SortableRange<decltype(filtered)> << ' '
              << SortableRange<decltype(transformed)> << '\n';
}
