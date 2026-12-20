#include <iostream>

using Pointer = int *;

int main() {
    int value{7};
    // const约束别名代表的整个指针类型。
    const Pointer pointer = &value;
    *pointer = 9;
    std::cout << value << "\n";
}
