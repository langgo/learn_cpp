#include <expected>
#include <iostream>
#include <string_view>

enum class NameError {
    empty
};

std::expected<void, NameError> validate_name(std::string_view name) {
    if (name.empty()) {
        // void 成功分支没有值，失败原因仍由 unexpected 保存。
        return std::unexpected(NameError::empty);
    }
    return {};
}

int main() {
    auto good = validate_name("cpp");
    auto bad = validate_name("");
    std::cout << std::boolalpha << "states " << good.has_value() << ' '
              << bad.has_value() << '\n';
    try {
        bad.value();
    } catch (const std::bad_expected_access<NameError> &error) {
        std::cout << "caught " << (error.error() == NameError::empty) << '\n';
    }
}
