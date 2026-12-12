// 对应《A Tour of C++》§7.3.1；原书第 78—79 页。
// 来源说明：输入对照：内存流代替原书 file.txt，保留完整匹配和可选后缀，提示语改为 suffix。
// 教学重点：逐行搜索：匹配结果、可选捕获与结果的输入生命周期。

#include <cassert>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>

int main()
{
    // 用内存流提供确定输入；相同循环也适用于已打开的 ifstream。
    std::istringstream input{"office TX77845\nno address\nDC 20500-0001\n"};
    // 将模式放在行循环之外构造，避免每行重复处理正则记法。
    const std::regex postal{R"(\w{2}\s*\d{5}(-\d{4})?)"};
    int line_number = 0;
    int found = 0;
    // getline 消费换行但不把换行存进 line；读取失败时条件终止循环。
    for (std::string line; std::getline(input, line);) {
        ++line_number;
        // 结果保存指向本次 line 的迭代器；下次 getline 改写 line 后，不能继续使用旧结果。
        std::smatch matches;
        // 一次 search 返回本行起点之后的首个匹配；查找本行全部匹配应使用 regex_iterator。
        if (std::regex_search(line, matches, postal)) {
            ++found;
            // 完整匹配位于索引 0，唯一捕获组位于索引 1；可选组没参与时仍有结果槽。
            assert(matches.size() == 2);
            std::cout << line_number << ": " << matches[0] << '\n';
            // matched 区分捕获是否参与；后缀捕获包含连字符，不只是四个数字。
            if (matches[1].matched) {
                std::cout << "suffix: " << matches[1] << '\n';
            }
            // str() 复制结果，可在 line 下次修改后继续使用。
            const std::string copy = matches[0].str();
            assert(!copy.empty());
        }
    }
    // 验证没有漏掉两条地址，并确认 getline 循环最终观察到输入终点。
    assert(found == 2 && input.eof());
    if (found != 2 || !input.eof()) return 1;
}
