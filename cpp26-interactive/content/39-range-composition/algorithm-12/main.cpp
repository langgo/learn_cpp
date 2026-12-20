#include <iostream>
#include <ranges>
#include <vector>
#include <string>
#include <version>

int main() {
    // zip 按较短范围结束；视图的借用仍受底层元素寿命限制。
    auto numbers = std::views::iota(1) | std::views::take(5) | std::views::drop(1) |
                   std::views::reverse;
    for (int value : numbers)
        std::cout << value << " ";
    std::cout << "\n";
#if defined(__cpp_lib_ranges_zip) && __cpp_lib_ranges_zip >= 202110L
    std::vector<int> ids{10, 20, 30};
    std::vector<std::string> names{"A", "B"};
    for (auto [id, name] : std::views::zip(ids, names))
        std::cout << id << ":" << name << " ";
    std::cout << "\n";
#else
    std::cout << "zip unavailable\n";
#endif
}
