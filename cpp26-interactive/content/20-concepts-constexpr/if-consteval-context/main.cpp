#include <iostream>

consteval int fixed_square(int value) {
    return value * value;
}

constexpr int square(int value) {
    if consteval {
        // 这个分支是立即函数上下文，允许传递当前求值中的参数。
        return fixed_square(value);
    } else {
        return value * value;
    }
}

int main() {
    constexpr int fixed = square(6);
    int input{};
    if (!(std::cin >> input) || input < -100 || input > 100) {
        std::cout << "invalid input\n";
        return 0;
    }
    std::cout << fixed << ' ' << square(input) << '\n';
}
