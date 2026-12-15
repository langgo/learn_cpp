#include <expected>
#include <iostream>
#include <optional>
#include <string>
#include <variant>

enum class Error {
    failed
};

int main() {
    std::optional<int> optional_value;
    std::expected<int, Error> expected_value;
    std::variant<int, std::string> variant_value;
    // 三种默认构造含义不同，不能统一称为“空”。
    std::cout << std::boolalpha << "optional " << optional_value.has_value() << '\n';
    std::cout << "expected " << expected_value.has_value() << ' ' << *expected_value
              << '\n';
    std::cout << "variant " << variant_value.index() << ' '
              << std::get<int>(variant_value) << '\n';
}
