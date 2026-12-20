#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> values{1, 2, 3, 4};
    int limit{2};
    auto selected = values | std::views::filter([limit](int value) {
                        return value > limit;
                    });
    limit = 100;
    std::cout << "captured:";
    for (int value : selected) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';

    // 前一次遍历已经让 filter_view 缓存了首次匹配位置 3。
    values[0] = 5;
    auto fresh = values | std::views::filter([](int value) {
                     return value > 2;
                 });
    std::cout << "cached " << *selected.begin() << " fresh " << *fresh.begin() << '\n';
}
