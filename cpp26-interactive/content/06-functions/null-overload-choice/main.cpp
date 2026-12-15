#include <iostream>

const char *select(int) {
    return "integer";
}

const char *select(const char *text) {
    return text == nullptr ? "null pointer" : "text";
}

int main() {
    // 实参类型决定精确匹配与空指针转换如何比较。
    std::cout << select(0) << '\n';
    std::cout << select(nullptr) << '\n';
}
