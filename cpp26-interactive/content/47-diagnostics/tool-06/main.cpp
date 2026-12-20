#include <iostream>
#include <span>
#include <expected>
#include <string>
#include <vector>

std::expected<int, std::string> first_value(std::span<const int> values) {
    if (values.empty())
        return std::unexpected(std::string{"empty"});
    return values.front();
}

int main() {
    // 调用期间借用 owner，返回的整数副本在 owner 析构后仍可读取。
    auto good = [] {
        const std::vector<int> owner{7};
        return first_value(owner);
    }();
    auto empty = first_value(std::span<const int>{});
    if (good)
        std::cout << *good << "\n";
    if (!empty)
        std::cout << empty.error() << "\n";
}
