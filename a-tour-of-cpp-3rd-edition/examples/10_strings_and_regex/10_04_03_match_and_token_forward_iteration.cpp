/*
文件：examples/10_strings_and_regex/10_04_03_match_and_token_forward_iteration.cpp
示例：逐个读取正则找到的单词和逗号间文本
作用：先搜索空白后的单词，再保存全部六个单词，最后按逗号分出三个文本片段。
知识点：
  - 递增 sregex_iterator 会继续搜索；默认构造的迭代器用来判断搜索已结束。
  - 要求前导空白的模式会漏掉开头的 aa；单词模式可以找到它。
  - sregex_token_iterator 使用 -1 时读取没有被模式匹配的部分。
  - 搜索期间输入和模式必须保持有效；复制得到的 string 不依赖输入，可以独立保存。
背景与标准：
  对应《A Tour of C++》第三版 §10.4.3；原书第 135—136 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    const std::string input{"aa as; asd ++e^asdf asdfg"};
    const std::regex preceded{R"(\s+(\w+))"};
    const std::regex word{R"((\w+))"};
    std::vector<std::string> all_words;

    // 迭代器继续搜索时需要 input 和模式都保持有效；已匹配的字符直接引用 input 中的内容。
    for (std::sregex_iterator it{input.begin(), input.end(), preceded}; it != std::sregex_iterator{}; ++it)
        std::cout << "preceded: " << (*it)[1] << '\n';

    // word 不要求前面有空白，所以开头的 aa 和标点旁的单词也能找到。
    for (std::sregex_iterator it{input.begin(), input.end(), word}; it != std::sregex_iterator{}; ++it) {
        // str() 返回单词字符的副本，存入 vector 后可独立使用。
        all_words.push_back((*it)[1].str());
        std::cout << "word: " << all_words.back() << '\n';
    }

    assert(all_words.size() == 6 && all_words.front() == "aa");

    const std::string csv{"one,two,three"};
    const std::regex delimiter{","};

    // -1 读取未被逗号匹配的部分，也就是逗号之间的文本。
    for (std::sregex_token_iterator it{csv.begin(), csv.end(), delimiter, -1}; it != std::sregex_token_iterator{}; ++it)
        std::cout << "token: " << *it << '\n';

    using Category = std::iterator_traits<std::sregex_iterator>::iterator_category;

    static_assert(std::is_same<Category, std::forward_iterator_tag>::value, "regex iterator is forward");
}
