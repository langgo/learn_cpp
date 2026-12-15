#include <iostream>
#include <expected>
#include <limits>

enum class DivideError {
    zero_divisor,
    overflow,
};

std::expected<int, DivideError> quotient(int dividend, int divisor) {
    if (divisor == 0)
        return std::unexpected(DivideError::zero_divisor);
    // 除以 -1 会变号，先排除变号后无法用 int 表示的输入。
    if (divisor == -1 && dividend < -std::numeric_limits<int>::max())
        return std::unexpected(DivideError::overflow);
    return dividend / divisor;
}

void print_result(std::expected<int, DivideError> result) {
    if (result) {
        std::cout << "quotient: " << *result << "\n";
        return;
    }
    switch (result.error()) {
    case DivideError::zero_divisor:
        std::cout << "division by zero\n";
        break;
    case DivideError::overflow:
        std::cout << "quotient out of range\n";
        break;
    }
}

int main() {
    print_result(quotient(0, 2));
    print_result(quotient(7, 0));
    print_result(quotient(std::numeric_limits<int>::min(), -1));
}
