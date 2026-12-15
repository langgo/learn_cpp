#include <iostream>
#include <limits>
#include <numeric>
#include <version>

#if __has_include(<stdckdint.h>)
#include <stdckdint.h>
#endif

int main() {
#if defined(__cpp_lib_stdckdint_h) && defined(__cpp_lib_saturation_arithmetic) &&      \
    __cpp_lib_saturation_arithmetic >= 202603L
    constexpr int limit = std::numeric_limits<int>::max();
    constexpr int delta = 1;
    int result{};
    const bool fits = !ckd_add(&result, limit, -1);
    std::cout << std::boolalpha << fits << ' ' << (result == limit - 1) << '\n';

    // 报告越界与返回夹紧后的值是两种不同的接口约定。
    const bool overflow = ckd_add(&result, limit, delta);
    const int saturated = std::saturating_add(limit, delta);
    std::cout << (overflow ? "overflow" : "fits") << ' ' << (saturated == limit)
              << '\n';
#else
    // 两个接口都需要当前标准库提供。
    std::cout << "integer arithmetic unavailable: standard branch not executed\n";
#endif
}
