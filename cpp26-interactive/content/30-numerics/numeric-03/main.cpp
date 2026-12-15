#include <iostream>
#include <cmath>

void print_root(double value) {
    // 本例要求有限的实数结果，因此先拒绝非有限值和负数。
    if (!std::isfinite(value) || value < 0.0) {
        std::cout << "invalid input\n";
        return;
    }
    std::cout << std::sqrt(value) << "\n";
}

int main() {
    print_root(9.0);
    print_root(-1.0);
}
