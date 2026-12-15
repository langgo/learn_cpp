#include <iostream>

int main() {
    double hundreds{1.25e2};
    double fraction{1.25e-1};
    // 十进制指数乘十的幂：125 与 0.125。
    std::cout << hundreds << " " << fraction << "\n";
    double three{0x1.8p1};
    double eighth{0x1p-3};
    // 十六进制有效数配合二的幂：1.5×2 与 1×2^-3。
    std::cout << three << " " << eighth << "\n";
}
