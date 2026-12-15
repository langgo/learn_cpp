#include <iostream>
#include <charconv>
#include <string_view>
#include <system_error>

int main() {
    std::string_view record{"42x, Ada"};
    std::string_view field = record.substr(0, 3);
    const char *first = field.data();
    const char *last = first + field.size();
    int value = 0;
    // 解析范围是 [first, last)，field 后面的逗号不属于范围。
    auto result = std::from_chars(first, last, value);
    bool parsed = result.ec == std::errc{};
    bool reached_end = result.ptr == last;
    std::cout << value << " " << (result.ptr - first) << " " << std::boolalpha << parsed
              << " " << reached_end << "\n";
}
