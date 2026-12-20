#include <iostream>

int increase_copy(int value) {
    return ++value;
}

void increase_reference(int &value) {
    ++value;
}

int read(const int &value) {
    return value;
}

int main() {
    int number = 3;
    // 三次操作都使用同一个调用方变量。
    std::cout << "copy result: " << increase_copy(number) << '\n';
    std::cout << "after copy: " << number << '\n';
    increase_reference(number);
    std::cout << "after reference: " << number << '\n';
    std::cout << "read: " << read(number) << '\n';
}
