#include <iostream>
#include <random>

int main() {
    // 固定种子便于实验，不提供密码学安全性。
    std::mt19937 engine{42};
    std::mt19937 replay{42};
    std::cout << std::boolalpha << (engine() == replay()) << "\n";

    std::uniform_int_distribution<int> distribution{1, 6};
    // 只核对闭区间保证，不依赖不同标准库的具体随机序列。
    bool in_range = true;
    for (int draw = 0; draw < 6; ++draw) {
        int value = distribution(engine);
        in_range = in_range && value >= 1 && value <= 6;
    }
    std::cout << in_range << "\n";
}
