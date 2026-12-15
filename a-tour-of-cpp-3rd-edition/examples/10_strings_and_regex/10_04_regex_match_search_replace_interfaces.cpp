/*
文件：examples/10_strings_and_regex/10_04_regex_match_search_replace_interfaces.cpp
示例：对照整段匹配、局部查找和替换
作用：对含两个邮编的句子检查整段匹配，找到第一个邮编，再把两个邮编都替换成占位文本。
知识点：
  - regex_match 要求整句都符合模式，句子中的其他文字会使它返回 false。
  - regex_search 只需在句子里找到一段；match[0] 保存第一段命中。
  - regex_replace 默认替换全部互不重叠的匹配，返回新字符串，不修改原输入。
背景与标准：
  对应《A Tour of C++》第三版 §10.4；原书第 130—130 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    // \w 也接受数字和下划线；这个模式只检查写法，不查真实州代码或邮编。
    const std::regex pattern{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    const std::string address{"Visit TX 77845 or DC 20500-0001"};
    const bool complete = std::regex_match(address, pattern);
    std::smatch match;
    const bool found = std::regex_search(address, match, pattern);

    assert(!complete && found && match[0] == "TX 77845");

    std::cout << "complete: " << std::boolalpha << complete << "; first: " << match[0] << '\n';

    // 把句子中的两个邮编都替换掉，返回新字符串，address 本身没有改动。
    std::cout << std::regex_replace(address, pattern, "[postal code]") << '\n';
}
