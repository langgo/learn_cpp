#include <iostream>

int main() {
    // 先计算整数除法，再把结果转换为 double。
    double result = 7 / 2;
    std::cout << result << "\n";
    // 仅把除数换成 double，除法本身就变成浮点运算。
    result = 7 / 2.0;
    std::cout << result << "\n";
}
