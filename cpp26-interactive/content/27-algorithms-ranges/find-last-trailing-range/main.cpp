#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <ranges>
#include <version>

int main() {
#if defined(__cpp_lib_ranges_find_last) && __cpp_lib_ranges_find_last >= 202207L
    const std::array events{0, 4, 0, 7, 8};
    const int marker = 0;
    const auto hit = std::ranges::find_last(events, marker);
    // 有边界的前进也适用于查找失败的空子区间。
    const auto start = std::ranges::next(hit.begin(), 1, hit.end());
    std::cout << std::ranges::distance(hit) << ' '
              << std::ranges::distance(start, hit.end()) << '\n';
#else
    // 标准库尚未提供这一算法时，只显示接口检测。
    std::cout << "find_last unavailable: standard branch not executed\n";
#endif
}
