#include <climits>
#include <iostream>
#include <limits>

int main() {
    // static_assert 检查标准保证；具体字节数仍是当前实现的观测值。
    static_assert(sizeof(long) >= sizeof(int), "long is not narrower than int");
    std::cout << std::boolalpha << "guaranteed " << (sizeof(long) >= sizeof(int))
              << '\n';
    std::cout << "current " << sizeof(int) << ' ' << sizeof(long) << ' ' << CHAR_BIT
              << '\n';
    std::cout << "implementation " << std::numeric_limits<char>::is_signed << '\n';
}
