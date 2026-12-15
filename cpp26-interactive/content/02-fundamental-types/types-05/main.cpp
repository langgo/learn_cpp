#include <iostream>

int main() {
    int balance{-2};
    std::cout << "balance: " << balance << "\n";
    // 普通整数到 bool 的转换只区分零与非零。
    bool present = balance;
    std::cout << "present: " << std::boolalpha << present << "\n";
}
