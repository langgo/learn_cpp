#include <iostream>

int runtime_value() {
    return 9;
}

constexpr int choose(bool fixed) {
    // 常量求值选择 true 时，不会执行普通函数调用。
    return fixed ? 7 : runtime_value();
}

int main() {
    constexpr int first = choose(true);
    std::cout << first << ' ' << choose(false) << '\n';
}
