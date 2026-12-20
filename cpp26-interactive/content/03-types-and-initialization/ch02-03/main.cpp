#include <iostream>

int main() {
    auto count = 3;
    // 无后缀小数字面量使推导结果成为双精度浮点类型。
    auto price = 3.5;
    // 类型在初始化时已固定，后续赋值仍按整数转换规则处理。
    std::cout << "before: " << count << " " << price << "\n";
    count = 7;
    std::cout << "after: " << count << " " << price << "\n";
}
