// 对应《A Tour of C++》第三版 §10.5；原书第 136—136 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    using namespace std::literals::string_literals;
    using namespace std::literals::string_view_literals;
    auto owner = "first_value"s;
    const std::string_view view{owner};
    const std::regex identifier{R"([_[:alpha:]]\w*)"};
    const bool accepted = std::regex_match(view.begin(), view.end(), identifier);
    assert(accepted && view.substr(0, 5) == "first"sv);
    // 可写 span 借用同一段字符；避免增长 owner，以免使视图失效。
    std::span<char> writable{owner.data(), owner.size()};
    writable.front() = 'F';
    std::cout << "owned: " << owner << "; borrowed: " << view << '\n';
}
