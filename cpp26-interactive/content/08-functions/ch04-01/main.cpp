#include <iostream>

// 整数形参是本次调用的独立对象；本例的两数之和在整数范围内。
int add(int left, int right) {
    return left + right;
}

int main() {
    // 返回的整数用来初始化调用方的结果变量。
    int answer = add(20, 22);
    std::cout << answer << "\n";
}
