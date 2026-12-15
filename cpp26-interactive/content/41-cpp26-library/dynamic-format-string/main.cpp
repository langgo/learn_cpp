#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>
#include <version>
#if __has_include(<format>)
#include <format>
#endif

int main() {
    // 动态封装只借用格式字符串，错误在实际格式化时报告。
#if defined(__cpp_lib_format) && __cpp_lib_format >= 202603L
    using Dynamic = decltype(std::dynamic_format(std::string_view{}));
    static_assert(!std::is_copy_constructible_v<Dynamic>);
    static_assert(!std::is_move_constructible_v<Dynamic>);

    std::string pattern = "value={:04d}";
    std::cout << std::format(std::dynamic_format(pattern), 7) << "\n";

    pattern = "value={:s}";
    try {
        std::cout << std::format(std::dynamic_format(pattern), 7) << "\n";
    } catch (const std::format_error &) {
        std::cout << "format_error\n";
    }
#else
    std::cout << "dynamic_format unavailable: standard branch not executed\n";
#endif
}
