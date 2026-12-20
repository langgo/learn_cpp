#include <iostream>

// 演示配置：ignore；不把违反前置条件称为正确调用。
int identity(int value) pre(value >= 0) {
    return value;
}

int main() {
    std::cout << identity(-1) << "\n";
}
