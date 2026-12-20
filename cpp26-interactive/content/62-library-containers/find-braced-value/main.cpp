#include <algorithm>
#include <array>
#include <iostream>
#include <version>

struct Cell {
    int row;
    int column;
    bool operator==(const Cell &) const = default;
};

int main() {
#if __cpp_lib_algorithm_default_value_type >= 202403L
    std::array cells{Cell{1, 2}, Cell{3, 1}};
    // 默认值类型使查找参数可以用裸花括号初始化。
    auto hit = std::ranges::find(cells, {3, 1});
    if (hit != cells.end()) {
        std::cout << hit - cells.begin() << '\n';
    } else {
        std::cout << "missing\n";
    }
#else
    // 只报告库支持情况，不用替代接口冒充本次验证。
    std::cout << "braced find unavailable\n";
#endif
}
