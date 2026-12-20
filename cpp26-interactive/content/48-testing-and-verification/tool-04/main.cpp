#include <iostream>
#include <stdexcept>

int sum_to(int upper) {
    // 先约束范围，保证循环递增与累计均不会发生有符号溢出。
    if (upper < 0 || upper > 100)
        throw std::out_of_range{"upper must be in [0, 100]"};
    int sum{};
    for (int value = 1; value <= upper; ++value)
        sum += value;
    return sum;
}

int main() {
    const int cases[]{0, 1, 3, 100};
    // 覆盖空和、单项、普通值和最大允许值。
    for (int upper : cases) {
        std::cout << upper << " " << sum_to(upper) << "\n";
    }
}
