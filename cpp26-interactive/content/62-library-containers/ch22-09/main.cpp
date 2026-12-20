#include <iostream>
#include <array>
#include <ranges>
#include <version>

int main() {
#if defined(__cpp_lib_ranges_concat)
    std::array<int, 2> first{1, 2};
    std::array<int, 2> second{3, 4};
    // 视图借用两段数组；两者必须在整个遍历期间存活。
    auto combined = std::views::concat(first, second);
    first[0] = 9;
    for (int value : combined)
        std::cout << value << " ";
    std::cout << "\n";
// 缺少拼接视图接口时只运行提示，不执行范围遍历。
#else
    std::cout << "concat unavailable: standard branch not executed\n";
#endif
}
