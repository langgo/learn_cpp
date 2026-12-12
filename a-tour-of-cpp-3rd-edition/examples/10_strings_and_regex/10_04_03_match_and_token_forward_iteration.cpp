// 对应《A Tour of C++》第三版 §10.4.3；原书第 135—136 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    const std::string input{"aa as; asd ++e^asdf asdfg"};
    const std::regex preceded{R"(\s+(\w+))"};
    const std::regex word{R"((\w+))"};
    std::vector<std::string> all_words;
    // 正则迭代器及其结果借用 input 和 regex；两者保持存活。
    for (std::sregex_iterator it{input.begin(), input.end(), preceded}; it != std::sregex_iterator{}; ++it)
        std::cout << "preceded: " << (*it)[1] << '\n';
    for (std::sregex_iterator it{input.begin(), input.end(), word}; it != std::sregex_iterator{}; ++it) {
        all_words.push_back((*it)[1].str());
        std::cout << "word: " << all_words.back() << '\n';
    }
    assert(all_words.size() == 6 && all_words.front() == "aa");
    const std::string csv{"one,two,three"};
    const std::regex delimiter{","};
    // -1 选择未匹配片段，而非正则捕获组。
    for (std::sregex_token_iterator it{csv.begin(), csv.end(), delimiter, -1}; it != std::sregex_token_iterator{}; ++it)
        std::cout << "token: " << *it << '\n';
    using Category = std::iterator_traits<std::sregex_iterator>::iterator_category;
    static_assert(std::is_same<Category, std::forward_iterator_tag>::value, "regex iterator is forward");
}
