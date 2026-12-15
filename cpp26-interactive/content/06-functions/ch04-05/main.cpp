#include <iostream>

void show(int value) {
    std::cout << "int: " << value << "\n";
}
void show(double value) {
    std::cout << "double: " << value << "\n";
}

int main() {
    // 整数字面量优先匹配整数形参，无需类型转换。
    show(3);
    // 无后缀小数精确匹配双精度版本；单精度实参则优先做浮点提升。
    show(3.5);
}
