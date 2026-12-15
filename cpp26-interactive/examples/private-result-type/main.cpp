#include "store.hpp"

#include <iostream>

int main() {
    // 调用公开函数并让编译器推导对象类型。
    auto ticket = Store::issue();
    std::cout << ticket.code << '\n';
}
