#include <iostream>

constexpr int square(int value) {
    return value * value;
}

int main() {
    // 常量对象的初始化要求常量求值，下面的静态断言在编译期检查。
    constexpr int fixed = square(6);
    static_assert(fixed == 36);
    int value{};
    if (std::cin >> value) {
        // 运行期输入先限制范围，保证后面的整数平方可表示。
        if (value >= -100 && value <= 100)
            std::cout << square(value) << "\n";
        else
            std::cout << "input out of range\n";
    } else {
        std::cout << "invalid input\n";
    }
}
