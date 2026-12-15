#include <iostream>
#include <limits>

int main() {
    // 每行依次查询一种有符号整数的最小值和最大值。
    std::cout << std::numeric_limits<short>::min() << " "
              << std::numeric_limits<short>::max() << "\n";
    std::cout << std::numeric_limits<int>::min() << " "
              << std::numeric_limits<int>::max() << "\n";
    std::cout << std::numeric_limits<long>::min() << " "
              << std::numeric_limits<long>::max() << "\n";
    std::cout << std::numeric_limits<long long>::min() << " "
              << std::numeric_limits<long long>::max() << "\n";
}
