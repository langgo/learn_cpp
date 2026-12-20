#include <expected>
#include <iostream>
#include <string>

int main() {
    std::expected<int, std::string> source = std::unexpected("missing");
    // 恢复时可改用错误码类型，成功值的类型仍为 int。
    auto recovered = source.or_else([](const std::string &) {
        return std::expected<int, int>{6};
    });
    auto adjusted = recovered.transform([](int value) {
        return value + 1;
    });
    std::cout << std::boolalpha << source.has_value() << ' ' << recovered.value() << ' '
              << adjusted.value() << '\n';
}
