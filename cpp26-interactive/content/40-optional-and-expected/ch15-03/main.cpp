#include <iostream>
#include <expected>
#include <limits>
#include <string_view>

using Result = std::expected<int, std::string_view>;

Result double_nonnegative(int number) {
    std::cout << "double step\n"; // 入口标记：已有错误不会走到这里。
    if (number < 0)
        return std::unexpected(std::string_view{"negative"});
    // 检查乘法结果可表示后，再实际计算。
    if (number > std::numeric_limits<int>::max() / 2)
        return std::unexpected(std::string_view{"too large"});
    return number * 2;
}

void print_doubled(Result input) {
    // 只有成功状态会调用回调；已有错误直接传到结果。
    auto result = input.and_then(double_nonnegative);
    if (result)
        std::cout << *result << "\n";
    else
        std::cout << result.error() << "\n";
}

int main() {
    print_doubled(3);
    print_doubled(std::unexpected(std::string_view{"missing"}));
    print_doubled(-1);
    print_doubled(std::numeric_limits<int>::max());
}
