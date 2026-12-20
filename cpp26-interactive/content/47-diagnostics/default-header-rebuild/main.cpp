#include <iostream>

// 调用者从可见声明选择默认表达式；定义不重复指定默认实参。
int shipping(int units = 2);

int shipping(int units) {
    return units * 10;
}

int main() {
    std::cout << shipping() << '\n';
}
