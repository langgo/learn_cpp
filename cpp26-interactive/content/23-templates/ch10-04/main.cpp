#include <iostream>

template <class T>
// 两个位置共同推导同一个类型，推导阶段不会先做普通数值转换。
T add(T left, T right) {
    return left + right;
}

int main() {
    std::cout << add(2, 3) << "\n";
    // 显式确定类型后，整数实参再按函数参数要求转换为浮点数。
    std::cout << add<double>(2, 3.5) << "\n";
}
