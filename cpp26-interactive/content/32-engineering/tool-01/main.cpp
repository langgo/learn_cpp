#include <iostream>

namespace calc {
int add(int left, int right);
// 网页单文件补全；真实定义位于配套calc.cpp。
int add(int left, int right) {
    return left + right;
}
}

int main() {
    std::cout << calc::add(20, 22) << "\n";
}
