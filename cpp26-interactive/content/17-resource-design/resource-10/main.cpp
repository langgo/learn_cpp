#include <iostream>
#include <stdexcept>
#include <exception>

void raise_again() {
    try {
        throw std::runtime_error("original");
    }
    // 无表达式重抛保留当前异常对象。
    catch (const std::exception &error) {
        static_cast<void>(error);
        throw;
    }
}

int main() {
    try {
        raise_again();
    } catch (const std::runtime_error &error) {
        std::cout << error.what() << "\n";
    } catch (const std::exception &) {
        std::cout << "base exception\n";
    }
}
