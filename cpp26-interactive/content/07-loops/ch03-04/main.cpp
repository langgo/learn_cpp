#include <iostream>

int main() {
    int sum{};
    for (int i = 1; i <= 3; ++i) {
        // 在更新后输出本轮 i 和 sum，逐轮核对状态。
        sum += i;
        std::cout << i << " " << sum << "\n";
    }
    std::cout << "sum: " << sum << "\n";
}
