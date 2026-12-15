#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector scores{2, 4, 9};
    auto input = scores | std::views::as_input;
    auto first = input.begin();

    // 改动仍写到原向量的第一个元素。
    *first = 7;
    std::cout << scores.front() << ' ' << input.size() << '\n';
}
