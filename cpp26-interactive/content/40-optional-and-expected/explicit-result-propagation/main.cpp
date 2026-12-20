#include <charconv>
#include <expected>
#include <iostream>
#include <string>
#include <string_view>

enum class PortError {
    invalid
};

[[nodiscard("check the parse result")]]
std::expected<int, PortError> parse_port(std::string_view text) {
    int value{};
    auto result = std::from_chars(text.data(), text.data() + text.size(), value);
    if (result.ec != std::errc{} || result.ptr != text.data() + text.size()) {
        return std::unexpected(PortError::invalid);
    }
    return value;
}

std::expected<std::string, PortError> endpoint(std::string_view text) {
    auto port = parse_port(text);
    if (!port) {
        // 显式传播同一个错误，不构造看似有效的 endpoint 字符串。
        return std::unexpected(port.error());
    }
    return std::string{"localhost:"} + std::to_string(*port);
}

int main() {
    for (std::string_view text : {"8080", "bad"}) {
        auto result = endpoint(text);
        if (result) {
            std::cout << *result << '\n';
        } else {
            std::cout << "invalid port\n";
        }
    }
}
