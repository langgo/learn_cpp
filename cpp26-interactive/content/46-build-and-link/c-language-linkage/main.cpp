#include <iostream>

// 全局命名空间中的声明指定 C 语言链接，函数体仍按 C++ 编译。
extern "C" {
int adjust(int value);
}

// 没有新的链接说明时，定义继承前面声明的 C 语言链接。
int adjust(int value) {
    return value + 1;
}

int main() {
    std::cout << adjust(3) << '\n';
    return 0;
}
