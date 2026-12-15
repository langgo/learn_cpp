#include <iostream>
#include <ranges>
#include <vector>

void print(const auto &range) {
    for (int value : range) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

int main() {
    std::vector<int> values{1, 2, 3};
    auto scaled = values | std::views::transform([](int value) {
                      return value * 10;
                  });
    // 建立 view 后修改现有元素；遍历时才读取并计算。
    values[1] = 7;
    print(scaled);
    values[0] = 9;
    print(scaled);
}
