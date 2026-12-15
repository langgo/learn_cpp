#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

bool almost_equal(double left, double right, double relative, double absolute) {
    // 相对容差随量级变化，绝对容差保护接近零的比较。
    if (left == right) {
        return true;
    }
    if (!std::isfinite(left) || !std::isfinite(right)) {
        return false;
    }
    const double difference = std::abs(left - right);
    const double scale = std::max(std::abs(left), std::abs(right));
    return difference <= std::max(absolute, relative * scale);
}

int main() {
    const double calculated = 0.1 + 0.2;
    const double expected = 0.3;
    std::cout << std::setprecision(std::numeric_limits<double>::max_digits10)
              << calculated << '\n'
              << expected << '\n';
    std::cout << std::boolalpha << (calculated == expected) << ' '
              << almost_equal(calculated, expected, 1e-12, 1e-15) << '\n';
    const double next = std::nextafter(1.0, std::numeric_limits<double>::infinity());
    std::cout << (next > 1.0) << ' '
              << (next - 1.0 == std::numeric_limits<double>::epsilon()) << '\n';
}
