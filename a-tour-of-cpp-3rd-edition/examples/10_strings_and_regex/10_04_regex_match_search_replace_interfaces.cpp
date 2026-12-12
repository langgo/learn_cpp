// 对应《A Tour of C++》第三版 §10.4；原书第 130—130 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // \w 包含数字与下划线；此模式只检查形式，不核验真实州代码。
    const std::regex pattern{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    const std::string address{"Visit TX 77845 or DC 20500-0001"};
    const bool complete = std::regex_match(address, pattern);
    std::smatch match;
    const bool found = std::regex_search(address, match, pattern);
    assert(!complete && found && match[0] == "TX 77845");
    std::cout << "complete: " << std::boolalpha << complete << "; first: " << match[0] << '\n';
    std::cout << std::regex_replace(address, pattern, "[postal code]") << '\n';
}
