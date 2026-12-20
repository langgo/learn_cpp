#include <iostream>

int main() {
    // 空花括号为 int 提供确定的初值。
    int safe{};
    std::cout << safe << "\n";
    // 错误行为（C++26）：读取未初始化的普通自动存储期 int。
    // int missing;
    // std::cout << missing;

    // 未定义行为：读取未初始化的动态存储期 int。
    // int *dynamic_value = new int;
    // std::cout << *dynamic_value;
    // delete dynamic_value;
}
