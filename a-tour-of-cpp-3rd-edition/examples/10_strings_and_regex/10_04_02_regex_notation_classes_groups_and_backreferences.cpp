/*
文件：examples/10_strings_and_regex/10_04_02_regex_notation_classes_groups_and_backreferences.cpp
示例：查看正则量词、捕获组和反向引用的效果
作用：检查几种文本形式，比较多取与少取字符的结果，再提取标签并捕获非法模式异常。
知识点：
  - regex 默认使用修改过的 ECMAScript 规则；regex_match 检查全部输入。
  - 贪婪量词先尝试多取，惰性量词先尝试少取，两者都要满足后面的模式。
  - 非捕获组不增加捕获编号；反向引用要求后面再次出现前面捕获的同一段字符。
  - 构造非法模式时，regex 会抛出 regex_error。
背景与标准：
  对应《A Tour of C++》第三版 §10.4.2；原书第 131—135 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    // 验证标识符要检查全部字符；字符串里只找到一个合格片段还不够。
    const std::regex identifier{R"([_[:alpha:]]\w*)"};

    for (const std::string text : {"alpha", "_x2", "2bad", "has-space"})
        std::cout << text << ": " << std::boolalpha << std::regex_match(text, identifier) << '\n';

    const std::regex shape{R"(^A*B+C?$)"};
    const std::regex counted{R"(A{3}B{2,4}C*)"};

    assert(std::regex_match("BC", shape) && !std::regex_match("AABBCC", shape));
    assert(std::regex_match("AAABBC", counted) && !std::regex_match("AABBC", counted));

    const std::string repeated{"ababab"};
    std::smatch greedy, lazy;

    // 在 ababab 中搜索时，+ 先多取而得到 ababab，+? 先少取而得到 ab。
    const std::regex greedy_pattern{R"((ab)+)"};
    const std::regex lazy_pattern{R"((ab)+?)"};
    const bool greedy_found = std::regex_search(repeated, greedy, greedy_pattern);
    const bool lazy_found = std::regex_search(repeated, lazy, lazy_pattern);

    assert(greedy_found && lazy_found);

    std::cout << "greedy: " << greedy[0] << "; lazy: " << lazy[0] << '\n';

    // (?:...) 把几个分隔符写成一组但不保存结果；这里只把数字保存为第 1 个捕获组。
    const std::regex separators{R"((?:\s|:|,)*(\d*))"};
    const std::string separated{": ,123"};
    std::smatch number;
    const bool number_found = std::regex_match(separated, number, separators);

    assert(number_found && number.size() == 2 && number[1] == "123");

    const std::regex nested{R"((\d*)(\s(\w+))+)"};

    assert(nested.mark_count() == 3);

    // 结束标签必须重复第 1 组的标签名；这里只演示简单配对，不能解析任意 HTML。
    const std::regex tags{R"(<(.*?)>(.*?)</\1>)"};
    const std::string html{"Always look on the <b>bright</b> side of <b>life</b>."};

    for (std::sregex_iterator it{html.begin(), html.end(), tags}; it != std::sregex_iterator{}; ++it)
        std::cout << "tag: " << (*it)[1] << "; text: " << (*it)[2] << '\n';

    assert(tags.mark_count() == 2);

    std::cout << "capture counts nested/tags: " << nested.mark_count() << '/' << tags.mark_count() << '\n';

    // 构造 [ 这个不完整模式会抛出 regex_error；前面的搜索使用期间，输入和模式都还在。
    try { const std::regex invalid{"["}; (void)invalid; }
    catch (const std::regex_error&) { std::cout << "invalid pattern: regex_error\n"; }
}
