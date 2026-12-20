#include <iostream>

template <class T>
// 每种实参类型形成相应函数实例，参数仍按值接收。
T twice(T value) {
    // 具体类型必须支持相加，并允许把结果转换成返回类型。
    return value + value;
}

int main() {
    std::cout << twice(3) << " " << twice(2.5) << "\n";
}
