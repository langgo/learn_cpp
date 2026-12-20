#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> values{1, 2, 3};
    // 返回引用的变换视图仍能修改来源元素，返回值的视图只产生计算结果。
    auto references = values | std::views::transform([](int &value) -> int & {
                          return value;
                      });
    *references.begin() = 9;

    auto copies = values | std::views::transform([](int value) {
                      return value * 2;
                  });
    int first = *copies.begin();
    first = 0;
    std::cout << values[0] << ' ' << *copies.begin() << ' ' << first << '\n';
}
