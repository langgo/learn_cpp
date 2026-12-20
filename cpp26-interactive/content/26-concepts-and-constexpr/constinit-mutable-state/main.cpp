#include <iostream>

// 具有静态存储期；初始化满足静态初始化要求，但对象不是 const。
constinit int counter{1};

int main() {
    ++counter;
    std::cout << counter << '\n';
}
