#include <iostream>

int main() {
    int offset{3};
    // 捕获在创建闭包时完成，形参类型在每次调用时分别推导。
    auto add_offset = [offset](auto value) {
        return value + offset;
    };
    offset = 10;
    std::cout << add_offset(3) << " " << add_offset(2.5) << "\n";
}
