#include <iostream>
#include <cstdint>
#include <limits>

int main() {
// 精确宽度类型及其限值宏只在实现提供该类型时存在。
#ifdef INT32_MAX
    std::int32_t exact{42};
    std::cout << "int32_t available\n";
    std::cout << std::boolalpha
              << (std::numeric_limits<std::int32_t>::digits == 31 && exact == 42)
              << "\n";
#else
    std::cout << "int32_t unavailable\n";
#endif
    std::uint_least32_t at_least{42};
    std::cout << "least32 capacity: " << std::boolalpha
              << (std::numeric_limits<decltype(at_least)>::digits >= 32) << "\n";
}
