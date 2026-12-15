#include "twice.hpp"
#include <iostream>

int main() {
    // 调用点只看到声明，所需 int 实现在链接时由 twice.o 提供。
    std::cout << twice(3) << '\n';
}
