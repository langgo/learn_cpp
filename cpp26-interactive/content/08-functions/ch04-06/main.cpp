#include <iostream>

int main() {
    int offset{5};
    // 创建闭包时保存当前偏移量的副本。
    auto add_offset = [offset](int value) {
        return value + offset;
    };
    // 外部变量改变，闭包内保存的五保持不变。
    offset = 10;
    std::cout << add_offset(3) << "\n";
}
