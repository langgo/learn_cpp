#include <clocale>
#include <format>
#include <iostream>
#include <string>

int main() {
    std::setlocale(LC_NUMERIC, "C");
    const double rate = 7.25;
    std::cout << std::to_string(rate) << '\n';
    // 为文件字段明确指定小数位数。
    std::cout << std::format("{:.6f}", rate) << '\n';
}
