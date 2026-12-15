#include <iostream>
#include <optional>
#include <limits>

std::optional<int> quotient(int dividend, int divisor) {
    if (divisor == 0 ||
        (divisor == -1 && dividend < -std::numeric_limits<int>::max())) {
        return std::nullopt;
    }
    return dividend / divisor;
}

int main() {
    auto good = quotient(7, 2);
    if (good) {
        std::cout << "quotient: " << *good << "\n";
    }
    // 先检查输入，两个危险运算都不会真正执行。
    std::cout << std::boolalpha << "zero accepted: " << quotient(7, 0).has_value()
              << "\n";
    std::cout << "overflow accepted: "
              << quotient(std::numeric_limits<int>::min(), -1).has_value() << "\n";
}
