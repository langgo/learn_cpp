// 对应《A Tour of C++》第 3 版 §15.4.2（optional）；书页 210。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
std::optional<std::string> compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;
    return std::nullopt;
}
int sum(std::optional<int> first, std::optional<int> second)
{
    int result = 0;
    if (first) result += *first; // 解引用前检查是否有值。
    if (second) result += *second;
    return result;
}
int main()
{
    std::istringstream input{"hello\n"};
    if (auto message = compose_message(input)) std::cout << *message << '\n';
    assert(sum(17, 19) == 36 && sum(17, {}) == 17 && sum({}, {}) == 0);
    std::cout << sum(17, 19) << ' ' << sum(17, {}) << ' ' << sum({}, {}) << '\n';
    std::optional<int> empty;
    std::cout << "fallback=" << empty.value_or(8) << '\n';
    try {
        static_cast<void>(empty.value()); // value() 与 operator* 的错误行为不同。
        return 1;
    } catch (const std::bad_optional_access&) {
        std::cout << "checked access caught\n";
    }
}
