#include "adjust.h"
#include <iostream>

int main() {
    // 声明采用 C 语言链接，连接到单独按 C17 编译的实现。
    std::cout << adjust(3) << '\n';
    return 0;
}
