#include <iostream>

int main() {
    int input{};
    // 本例输入一个整数；const 允许使用运行时得到的初值。
    std::cin >> input;
    const int runtime_value = input;
    constexpr int fixed_value = 7;
    // 条件在编译时检查，错误时不会开始运行。
    static_assert(fixed_value == 7);
    std::cout << runtime_value << " " << fixed_value << "\n";
}
