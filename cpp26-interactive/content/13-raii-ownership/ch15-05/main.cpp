#include <iostream>
#include <stdexcept>

int divide_twelve(int divisor) {
    // 先拒绝零除数，异常发生时不会继续执行除法。
    if (divisor == 0) {
        throw std::invalid_argument("zero divisor");
    }
    return 12 / divisor;
}

int main() {
    try {
        std::cout << divide_twelve(0) << "\n";
        // 按引用接收异常，避免复制异常对象。
    } catch (const std::invalid_argument &error) {
        std::cout << error.what() << "\n";
    }
}
