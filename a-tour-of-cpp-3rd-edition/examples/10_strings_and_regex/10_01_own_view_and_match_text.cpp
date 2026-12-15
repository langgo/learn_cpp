/*
文件：examples/10_strings_and_regex/10_01_own_view_and_match_text.cpp
示例：读取已有字符串并检查整段文本
作用：让视图读取 TX 77845 的字符，再检查整段文本是否符合两个大写字母加五位数字的形式。
知识点：
  - string 保存并负责释放字符；string_view 只读取已有字符，使用时原存储必须还在。
  - regex_match 要求整段文本都符合模式，字母和数字之间允许空白。
  - 把视图的首尾位置传给匹配函数，按长度读取，不依赖末尾的零字符。
背景与标准：
  对应《A Tour of C++》第三版 §10.1；原书第 125—125 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    const std::string owner{"TX 77845"};

    // view 直接读取 owner 的字符，不复制；匹配和输出时 owner 都必须还在。
    const std::string_view view{owner};
    const std::regex pattern{R"([A-Z]{2}\s*\d{5})"};

    // 传入 view 的首尾位置；只有这整段字符都符合模式，regex_match 才返回 true。
    const bool matched = std::regex_match(view.begin(), view.end(), pattern);

    assert(matched);

    std::cout << "owner: " << owner << "; view size: " << view.size()
              << "; matched: " << std::boolalpha << matched << '\n';
}
