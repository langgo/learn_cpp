// 对应《A Tour of C++》§7.1；原书第 75 页。
// 来源说明：补充示例：原书引言没有日期程序，日期格式来自稍后的正则节。
// 教学重点：文本处理简介：字符串拥有内容，正则区分局部搜索与完整匹配。

#include <cassert>
#include <iostream>
#include <regex>
#include <string>

int main()
{
    // string 管理存储，regex 识别文本模式。
    // text 按值拥有字符存储，离开作用域时由 string 自动释放。
    const std::string text = "release: 2009-06-07";
    // C++11 原始字符串保留反斜杠；模式只检查四位年、两位月和日，不验证日历日期。
    const std::regex date{R"(\d{4}-\d{2}-\d{2})"};
    // smatch 保存指向输入的迭代器；这里 text 存活且未修改，匹配结果才能继续使用。
    std::smatch match;
    // search 允许前后存在其他文本；索引 0 表示找到的完整片段。
    // 匹配必须执行；assert 在定义 NDEBUG 时不会求值。
    const bool found = std::regex_search(text, match, date);
    assert(found);
    if (!found) return 1;
    std::cout << match[0] << '\n';
    // match 要求整个输入匹配，前缀 release: 使本次完整匹配失败。
    const bool whole = std::regex_match(text, date);
    assert(!whole);
    std::cout << "whole input: " << std::boolalpha << whole << '\n';
}
