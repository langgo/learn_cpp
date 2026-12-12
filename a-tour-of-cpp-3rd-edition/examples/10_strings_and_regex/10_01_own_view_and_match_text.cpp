// 对应《A Tour of C++》第三版 §10.1；原书第 125—125 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    const std::string owner{"TX 77845"};
    // 所有者在匹配期间保持存活，视图借用的字符才有效。
    const std::string_view view{owner};
    const std::regex pattern{R"([A-Z]{2}\s*\d{5})"};
    const bool matched = std::regex_match(view.begin(), view.end(), pattern);
    assert(matched);
    std::cout << "owner: " << owner << "; view size: " << view.size()
              << "; matched: " << std::boolalpha << matched << '\n';
}
