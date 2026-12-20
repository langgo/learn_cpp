#include <iostream>

int main() {
    // 空初始化器为这个整数提供零值。
    int count{};
    // 列表初始化检查窄化，不能静默丢掉浮点值的小数部分。
    int total{7};
    std::cout << count << " " << total << "\n";
}
