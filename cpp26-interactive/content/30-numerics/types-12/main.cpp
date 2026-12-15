#include <iostream>
#include <limits>
#include <cmath>

int main() {
    using Limits = std::numeric_limits<double>;
    std::cout << std::boolalpha;
    // min 是最小正正规值，lowest 才是最负有限值。
    std::cout << "limits: " << (Limits::min() > 0) << " " << (Limits::lowest() < 0)
              << "\n";
    if constexpr (Limits::has_quiet_NaN) {
        double value = Limits::quiet_NaN();
        std::cout << "nan: " << std::isnan(value) << "\n";
    } else {
        std::cout << "nan unavailable\n";
    }
    // 是否支持无穷大与是否支持 NaN 分别检测。
    if constexpr (Limits::has_infinity) {
        double value = Limits::infinity();
        std::cout << "infinity: " << std::isinf(value) << " " << std::isfinite(value)
                  << "\n";
    } else {
        std::cout << "infinity unavailable\n";
    }
}
