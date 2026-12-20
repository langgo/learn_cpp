#include <iostream>
#include <span>
#include <type_traits>

int main() {
    int values[]{6, 7, 8};
    // 计数值和长度是否写入类型是两个决策。
    unsigned count = 2;
    auto first = std::span{values + 0, count};
    std::cout << std::boolalpha << (decltype(first)::extent == std::dynamic_extent)
              << ' ' << first.size() << ' ' << first.back() << '\n';
}
