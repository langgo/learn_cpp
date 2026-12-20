#include <iostream>
#include <limits>
#include <numeric>

int main() {
    const int low = std::numeric_limits<int>::max() - 2;
    const int high = std::numeric_limits<int>::max();
    // midpoint 避免先计算 low+high 的有符号溢出。
    std::cout << std::midpoint(low, high) << '\n';
    std::cout << std::gcd(18, 24) << ' ' << std::lcm(18, 24) << '\n';
    std::cout << std::midpoint(0, 1) << ' ' << std::midpoint(1, 0) << '\n';
}
