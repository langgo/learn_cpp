#include <iostream>

void increase(int value) {
    // 递增只写入形参副本，调用方的整数保持原值。
    ++value;
    std::cout << value << "\n";
}

int main() {
    int number{7};
    increase(number);
    // 函数内的副本已经结束生命周期，原对象仍然存活。
    std::cout << number << "\n";
}
