#include <iostream>

using Transform = int (*)(int);
int identity(int value) {
    return value;
}
int zero(int) {
    return 0;
}
void print_result(int value, Transform callback) {
    if (callback == nullptr) {
        // 没有传入函数地址时，先结束这次调用。
        std::cout << "no callback\n";
        return;
    }
    std::cout << callback(value) << "\n";
}

int main() {
    std::cout << "identity: ";
    print_result(5, identity);
    std::cout << "zero: ";
    print_result(5, zero);
    print_result(5, nullptr);
}
