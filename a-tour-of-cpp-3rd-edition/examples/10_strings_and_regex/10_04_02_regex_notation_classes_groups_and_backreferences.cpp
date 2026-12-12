// 对应《A Tour of C++》第三版 §10.4.2；原书第 131—135 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // regex_match 检查全部输入，不能用局部命中代替标识符验证。
    const std::regex identifier{R"([_[:alpha:]]\w*)"};
    for (const std::string text : {"alpha", "_x2", "2bad", "has-space"})
        std::cout << text << ": " << std::boolalpha << std::regex_match(text, identifier) << '\n';
    const std::regex shape{R"(^A*B+C?$)"};
    const std::regex counted{R"(A{3}B{2,4}C*)"};
    assert(std::regex_match("BC", shape) && !std::regex_match("AABBCC", shape));
    assert(std::regex_match("AAABBC", counted) && !std::regex_match("AABBC", counted));
    const std::string repeated{"ababab"};
    std::smatch greedy, lazy;
    const std::regex greedy_pattern{R"((ab)+)"};
    const std::regex lazy_pattern{R"((ab)+?)"};
    const bool greedy_found = std::regex_search(repeated, greedy, greedy_pattern);
    const bool lazy_found = std::regex_search(repeated, lazy, lazy_pattern);
    assert(greedy_found && lazy_found);
    std::cout << "greedy: " << greedy[0] << "; lazy: " << lazy[0] << '\n';
    const std::regex separators{R"((?:\s|:|,)*(\d*))"};
    const std::string separated{": ,123"};
    std::smatch number;
    const bool number_found = std::regex_match(separated, number, separators);
    assert(number_found && number.size() == 2 && number[1] == "123");
    const std::regex nested{R"((\d*)(\s(\w+))+)"};
    assert(nested.mark_count() == 3);
    const std::regex tags{R"(<(.*?)>(.*?)</\1>)"};
    const std::string html{"Always look on the <b>bright</b> side of <b>life</b>."};
    for (std::sregex_iterator it{html.begin(), html.end(), tags}; it != std::sregex_iterator{}; ++it)
        std::cout << "tag: " << (*it)[1] << "; text: " << (*it)[2] << '\n';
    assert(tags.mark_count() == 2);
    std::cout << "capture counts nested/tags: " << nested.mark_count() << '/' << tags.mark_count() << '\n';
    // 非法模式会引发运行期异常；输入和正则对象保留到结果使用完毕。
    try { const std::regex invalid{"["}; (void)invalid; }
    catch (const std::regex_error&) { std::cout << "invalid pattern: regex_error\n"; }
}
