#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> values{1, 2, 3, 4};
    auto view = values | std::views::filter([](int value) {
                    return value > 2;
                }) |
                std::views::transform([](int value) {
                    return value * value;
                });
    // 遍历视图并把计算值存入新容器，结果拥有独立元素存储。
    auto result = std::ranges::to<std::vector<int>>(view);
    // 收集已经结束，之后修改输入不会改动保存的结果。
    values[2] = 5;
    for (int value : result)
        std::cout << value << " ";
    std::cout << "\n" << values[2] << "\n";
}
