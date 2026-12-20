#include <iostream>

unsigned long long factorial(int value) {
    // 负数和越过上限的输入在进入递归之前被拒绝。
    if (value < 0 || value > 20) {
        return 0;
    }
    std::cout << "enter " << value << '\n';
    unsigned long long result = 1;
    if (value != 0) {
        result = static_cast<unsigned long long>(value) * factorial(value - 1);
    }
    std::cout << "leave " << value << ": " << result << '\n';
    return result;
}

int main() {
    const unsigned long long result = factorial(3);
    std::cout << "factorial: " << result << '\n';
    std::cout << "21 accepted: " << std::boolalpha << (factorial(21) != 0) << '\n';
}
