#include <iostream>
#include <type_traits>

int main() {
    auto count = 8U;
    auto large = 8LL;
    auto ratio = 0.5F;
    auto ordinary = 0.5;
    // 这些小字面量可以由各自候选列表中的第一个类型表示。
    std::cout << std::boolalpha << std::is_same_v<decltype(count), unsigned int> << " "
              << std::is_same_v<decltype(large), long long> << " "
              << std::is_same_v<decltype(ratio), float> << " "
              << std::is_same_v<decltype(ordinary), double> << "\n";
}
