#include <iostream>
#include <numbers>
#include <iomanip>

int main() {
    // 标准常量按目标浮点类型提供值，不依赖M_PI扩展宏。
    constexpr double pi = std::numbers::pi_v<double>;
    std::cout << std::fixed << std::setprecision(3) << pi << "\n";
}
