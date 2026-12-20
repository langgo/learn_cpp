#include <iostream>
#include <type_traits>

int main() {
    // 字节以字符存储单位计量，这个断言不保证每字节一定有八位。
    static_assert(sizeof(char) == 1, "char is one byte");
    // 条件在编译期检查；不成立时阻止生成当前程序。
    static_assert(std::is_integral_v<int>, "integer required");
    std::cout << "checks passed\n";
}
