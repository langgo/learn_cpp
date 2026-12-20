#include <iostream>

constexpr int sum_to(int limit) {
    int total{0};
    // 本例只使用很小的非负上限，避免整数溢出。
    for (int value = 1; value <= limit; ++value) {
        total += value;
    }
    return total;
}

int main() {
    constexpr int total = sum_to(4);
    static_assert(total == 10, "sum from 1 to 4");
    std::cout << total << '\n';
}
