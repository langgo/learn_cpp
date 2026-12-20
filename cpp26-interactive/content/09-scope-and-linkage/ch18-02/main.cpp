#include <iostream>

// 声明提供类型接口；程序还需要参与链接的函数定义。
int add(int left, int right);
int add(int left, int right) {
    return left + right;
}

int main() {
    std::cout << add(20, 22) << "\n";
}
