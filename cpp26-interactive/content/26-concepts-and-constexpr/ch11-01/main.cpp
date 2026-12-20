#include <iostream>
#include <concepts>

// 标准整数概念也包含布尔类型，不检查输入数值的范围。
template <std::integral T>
// 满足类型约束后，函数体的运算仍必须遵守该类型的规则。
T twice(T value) {
    return value + value;
}

int main() {
    std::cout << twice(3) << "\n";
}
