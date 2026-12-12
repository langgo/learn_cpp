// 对应《A Tour of C++》第三版 §10.4.1；原书第 130—131 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::istringstream input{"Address TX77845\nAddress DC 20500-0001\nno code\n"};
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
            // sub_match 保存指向输入的迭代器；用 str() 复制后，才能在读取下一行后保留内容。
            saved.push_back(matches[0].str());
        }
    }
    assert(saved.size() == 2 && saved[1] == "DC 20500-0001");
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
    // smatch 只借用 multiline 的字符；搜索用的 regex 已经销毁。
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
    // 输入和模式均已销毁，复制出的 string 仍独立拥有字符。
    assert(independent_copy == "TX77845");
    std::cout << "copy after input destruction: " << independent_copy << '\n';
}
