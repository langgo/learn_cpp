#include <iostream>
#include <type_traits>

constexpr int context_marker() {
    if (std::is_constant_evaluated()) {
        return 1;
    }
    return 2;
}

int main() {
    constexpr int fixed = context_marker();
    // 流输出实参中的普通调用不属于要求常量求值的上下文。
    std::cout << fixed << ' ' << context_marker() << '\n';
}
