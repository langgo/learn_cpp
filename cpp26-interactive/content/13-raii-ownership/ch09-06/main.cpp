#include <iostream>

// 异常若逃出此函数会终止程序；这个承诺不检查整数溢出。
int square(int value) noexcept {
    return value * value;
}

int main() {
    // 异常规范查询不会执行函数；后面的普通调用才计算平方。
    std::cout << std::boolalpha << noexcept(square(3)) << " " << square(3) << "\n";
}
