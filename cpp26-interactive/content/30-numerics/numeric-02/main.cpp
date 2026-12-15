#include <iostream>
#include <array>
#include <numeric>
#include <functional>

int main() {
    std::array<int, 3> first{1, 2, 3};
    std::array<int, 3> second{4, 5, 6};
    // 显式在乘法前提升类型；初值只决定累加器，不会改所有子表达式。
    auto result = std::inner_product(first.begin(), first.end(), second.begin(), 0LL,
                                     std::plus<long long>{}, [](int left, int right) {
                                         return static_cast<long long>(left) * right;
                                     });
    std::cout << result << "\n";
}
