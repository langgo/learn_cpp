#include <iostream>
#include <utility>

int main() {
    int negative{-1};
    unsigned int limit{1};
    // 直接写 negative < limit 会先把负值转成 unsigned int。
    auto converted = static_cast<unsigned int>(negative);
    std::cout << std::boolalpha << "after conversion: " << (converted < limit) << "\n";
    // cmp_less 按整数值比较，负数始终小于无符号数。
    std::cout << "value comparison: " << std::cmp_less(negative, limit) << "\n";
}
