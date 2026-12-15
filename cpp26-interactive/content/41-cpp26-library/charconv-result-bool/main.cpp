#include <array>
#include <charconv>
#include <iostream>
#include <system_error>
#include <version>

int main() {
#if __cplusplus > 202302L && __cpp_lib_to_chars >= 202306L
    std::array<char, 4> buffer{};
    const auto result =
        std::to_chars(buffer.data(), buffer.data() + buffer.size(), 123);
    std::cout << std::boolalpha << "success " << static_cast<bool>(result) << ' '
              << (result.ec == std::errc{}) << '\n';
    if (result) {
        std::cout << "text ";
        std::cout.write(buffer.data(), result.ptr - buffer.data());
        std::cout << '\n';
    }

    std::array<char, 1> small{};
    // 条件转换整个 to_chars_result，而不是判断拆出的 ptr。
    if (auto [ptr, ec] = std::to_chars(small.data(), small.data() + small.size(), 42)) {
        std::cout << "small wrote " << ptr - small.data() << '\n';
    } else {
        // 只检查错误码和指针状态，不读取失败缓冲区的字符。
        std::cout << "small error " << (ec == std::errc::value_too_large)
                  << " ptr_nonnull " << (ptr != nullptr) << '\n';
    }
#else
    std::cout << "charconv result bool unsupported\n";
#endif
}
