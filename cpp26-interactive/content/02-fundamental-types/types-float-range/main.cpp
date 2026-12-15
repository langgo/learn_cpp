#include <iostream>
#include <limits>

int main() {
    std::cout << std::boolalpha;
    std::cout << "integer: " << (std::numeric_limits<int>::min() < 0) << '\n';
    // 同一个查询名在整数与浮点类型中表示不同的边界。
    std::cout << "floating: " << (std::numeric_limits<double>::min() < 0.0) << '\n';
    std::cout << "lower bound: " << (std::numeric_limits<double>::lowest() < 0.0)
              << '\n';
}
