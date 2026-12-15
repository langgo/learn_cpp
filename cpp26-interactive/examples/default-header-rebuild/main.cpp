#include "shipping.hpp"
#include <iostream>

int main() {
    // 这里按当前编译时可见的公共声明补入默认表达式。
    std::cout << shipping() << '\n';
}
