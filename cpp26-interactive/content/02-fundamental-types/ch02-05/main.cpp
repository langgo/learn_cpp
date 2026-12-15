#include <iostream>
#include <limits>

int main() {
    unsigned int count{0};
    // 无符号零值递减按模运算回绕，这不是有符号溢出。
    --count;
    // 比较类型自身的最大值，验证不依赖整数位宽。
    std::cout << std::boolalpha << (count == std::numeric_limits<unsigned int>::max())
              << "\n";
}
