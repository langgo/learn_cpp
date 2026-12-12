// 对应《A Tour of C++》第 3 版 §19.2.7（C++17 Standard-Library Components）；原书第 266 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

std::optional<int> parse(std::string_view text)
{
    int value = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || end != text.data() + text.size()) return std::nullopt;
    return value;
}
int main()
{
    auto value = parse("42");
    const auto invalid = parse("42x");
    if (!value) return 1; // 检查可选值后才能解引用。
    std::variant<int, std::string_view> result{*value};
    assert(value && *value == 42 && !invalid && std::get<int>(result) == 42);
    std::cout << "parsed=" << std::get<int>(result) << " invalid=" << std::boolalpha
              << invalid.has_value() << '\n';
}
