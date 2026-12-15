#include <iostream>
#include <limits>
#include <numeric>
#include <version>

int main() {
#if defined(__cpp_lib_saturation_arithmetic) &&                                        \
    __cpp_lib_saturation_arithmetic >= 202603L
    const int divisor = -1;
    // 分母为零时，到达饱和接口之前就处理失败。
    if (divisor == 0) {
        std::cout << "zero divisor\n";
        return 0;
    }
    const int minimum = std::numeric_limits<int>::min();
    const int maximum = std::numeric_limits<int>::max();
    const int result = std::saturating_div(minimum, divisor);
    std::cout << (result == maximum) << ' ' << std::saturating_div(-7, 2) << '\n';
#else
    // 需要提供当前接口名称的标准库实现。
    std::cout << "saturating_div unavailable: standard branch not executed\n";
#endif
}
