/*
文件：examples/10_strings_and_regex/10_04_01_line_search_and_capture_lifetime.cpp
示例：逐行查找邮编，并保存需要留下的结果
作用：在两行地址中找到邮编并复制保存，再检查模式销毁后和输入销毁后哪些结果仍能读取。
知识点：
  - regex_search 查找文本中的一段；matches[0] 是整段找到的内容。
  - 可选括号组没有参与匹配时，matched 为 false，要先检查再使用。
  - smatch 保存指向原输入的迭代器；str() 才把字符复制成独立的字符串。
  - 已有 smatch 的字符来自输入；模式可以先销毁，但输入存储必须继续有效。
背景与标准：
  对应《A Tour of C++》第三版 §10.4.1；原书第 130—131 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    std::istringstream input{"Address TX77845\nAddress DC 20500-0001\nno code\n"};

    // 括号保存可选的 -四位数字；没有这个后缀时，组还在，但 matched 是 false。
    const std::regex pattern{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    int line_number = 0;
    std::vector<std::string> saved;
    for (std::string line; std::getline(input, line);) {
        ++line_number;
        std::smatch matches;
        if (std::regex_search(line, matches, pattern)) {
            std::cout << line_number << ": " << matches[0] << '\n';
            if (matches.size() > 1 && matches[1].matched)
                std::cout << "capture: " << matches[1] << '\n';

            // 匹配结果指向当前 line 的字符；str() 复制这段字符，下一次改写 line 后副本仍能用。
            saved.push_back(matches[0].str());
        }
    }

    assert(saved.size() == 2 && saved[1] == "DC 20500-0001");

    // 逐行读取不会把两行一起交给搜索；这里保留中间换行，才能搜索跨行文本。
    const std::string multiline{"first\nsecond"};
    const bool across_lines = std::regex_search(multiline, std::regex{R"(first\nsecond)"});

    assert(across_lines);

    std::cout << "multiline: " << std::boolalpha << across_lines << '\n';

    std::smatch surviving_match;
    {
        const std::regex scoped_pattern{"first"};
        const bool found = std::regex_search(multiline, surviving_match, scoped_pattern);
        if (!found) return 1;
    }

    // 模式已经销毁，但 multiline 的字符还在，所以还能读取匹配结果。
    assert(surviving_match[0] == "first");

    std::cout << "match after regex destruction: " << surviving_match[0] << '\n';

    std::string independent_copy;
    {
        const std::string transient{"TX77845"};
        const std::regex scoped_pattern{R"(\w{2}\d{5})"};
        std::smatch borrowed_match;
        const bool found = std::regex_search(transient, borrowed_match, scoped_pattern);
        if (!found) return 2;
        independent_copy = borrowed_match[0].str();
    }

    // 原输入和模式都已销毁；independent_copy 保存了自己的字符，仍能读取。
    assert(independent_copy == "TX77845");

    std::cout << "copy after input destruction: " << independent_copy << '\n';
}
