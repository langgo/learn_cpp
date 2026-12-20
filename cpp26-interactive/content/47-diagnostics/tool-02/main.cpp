#include <iostream>
#include <stdexcept>

int total(int upper) {
    // 先约束范围，保证循环递增与累计均不会发生有符号溢出。
    if (upper < 0 || upper > 100)
        throw std::out_of_range{"upper must be in [0, 100]"};
    int sum{};
    for (int value = 1; value <= upper; ++value)
        sum += value;
    return sum;
}

int main() {
    try {
        std::cout << total(3) << "\n";
    } catch (const std::out_of_range &error) {
        // 参数错误在运行期报告，并以退出码表示失败。
        std::cerr << error.what() << "\n";
        return 1;
    }
}
