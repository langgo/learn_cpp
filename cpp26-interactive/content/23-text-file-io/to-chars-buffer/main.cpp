#include <array>
#include <charconv>
#include <iostream>
#include <system_error>

int main() {
    std::array<char, 2> buffer{};
    auto result = std::to_chars(buffer.data(), buffer.data() + buffer.size(), 42);
    if (result.ec != std::errc{}) {
        return 1;
    }
    // 只输出成功写入的范围；to_chars 不额外补零字符。
    std::cout.write(buffer.data(), result.ptr - buffer.data());
    std::cout << '\n';

    std::array<char, 1> small{};
    auto failed = std::to_chars(small.data(), small.data() + small.size(), 42);
    std::cout << "small rejected: " << std::boolalpha
              << (failed.ec == std::errc::value_too_large) << '\n';
}
