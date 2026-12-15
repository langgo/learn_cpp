#include <format>
#include <iostream>

int main() {
    const auto compact = std::format("{:08P}", nullptr);
    // 方括号让字段填充产生的空格可见。
    const auto aligned = std::format("{:>08P}", nullptr);
    const auto short_field = std::format("{:01P}", nullptr);
    std::cout << '[' << compact << "]\n"
              << '[' << aligned << "]\n"
              << '[' << short_field << "]\n";
}
