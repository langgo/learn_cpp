#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    // 空范围的 all_of 与 none_of 为真，any_of 为假，符合各自的量词含义。
    std::vector<int> values{2, 4, 7};
    auto even = [](int value) {
        return value % 2 == 0;
    };
    std::cout << std::count(values.begin(), values.end(), 4) << " "
              << std::count_if(values.begin(), values.end(), even) << "\n";
    std::cout << std::boolalpha << std::all_of(values.begin(), values.end(), even)
              << " " << std::any_of(values.begin(), values.end(), even) << " "
              << std::none_of(values.begin(), values.end(), even) << "\n";
    std::vector<int> empty;
    std::cout << std::all_of(empty.begin(), empty.end(), even) << " "
              << std::any_of(empty.begin(), empty.end(), even) << " "
              << std::none_of(empty.begin(), empty.end(), even) << "\n";
}
