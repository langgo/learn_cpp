#include <iostream>
#include <utility>
#include <type_traits>

void identify(int &) {
    std::cout << "lvalue\n";
}
void identify(int &&) {
    std::cout << "rvalue\n";
}

int main() {
    int value{7};
    int &&named = 8;
    // 变量有名字后，使用它的表达式是左值。
    identify(value);
    identify(named);
    identify(std::move(named));
    identify(9);
    static_assert(std::is_same<decltype((named)), int &>::value,
                  "named expression is lvalue");
    static_assert(std::is_same<decltype(std::move(named)), int &&>::value,
                  "move expression is xvalue");
}
