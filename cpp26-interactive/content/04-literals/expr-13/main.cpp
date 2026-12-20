#include <iostream>
#include <cstddef>
#include <type_traits>

int main() {
    auto long_value = 8L;
    auto signed_size = 8z;
    auto unsigned_size = 8uz;
    // 值八能由 long 与 long long 表示，两种后缀对应不同类型。
    std::cout << std::boolalpha << std::is_same_v<decltype(long_value), long> << " "
              << std::is_same_v<decltype(8LL), long long> << "\n";
    // z 不是固定 long，uz 也不是固定 unsigned long。
    std::cout
        << std::is_same_v<decltype(signed_size), std::make_signed_t<std::size_t>> << " "
        << std::is_same_v<decltype(unsigned_size), std::size_t> << "\n";
}
