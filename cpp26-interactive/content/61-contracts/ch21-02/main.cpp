#include <iostream>
#include <limits>

// 前置条件限定安全的输入范围，后置条件检查返回结果的一项性质。
int twice(const int value)
    pre(value >= 0 && value <= std::numeric_limits<int>::max() / 2)
        post(result : result >= value) {
    return value * 2;
}

int main() {
    std::cout << twice(3) << "\n";
}
