#include <iostream>
#include <limits>

int main() {
    constexpr unsigned int read_mask = 1U << 0;
    constexpr unsigned int write_mask = 1U << 2;
    unsigned int flags{read_mask};
    std::cout << "before: " << flags << "\n";
    // 位或设置标志，位与检查标志，取反后位与清除标志。
    flags |= write_mask;
    std::cout << flags << " " << std::boolalpha << ((flags & write_mask) != 0U) << "\n";
    flags &= ~write_mask;
    std::cout << flags << "\n";
    unsigned int position{3};
    // 移位数必须小于提升后左操作数的宽度，且不能为负。
    if (position < std::numeric_limits<unsigned int>::digits) {
        std::cout << (1U << position) << "\n";
    }
}
