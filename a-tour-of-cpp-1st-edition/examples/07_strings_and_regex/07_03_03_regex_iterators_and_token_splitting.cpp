// 对应《A Tour of C++》§7.3.3；原书第 83—84 页。
// 来源说明：原例补全：保留原输入与两种词模式，修正 ew 拼写；token 分割是补充。
// 教学重点：正则迭代：遍历匹配、未匹配区间和借用对象的有效期。

#include <cassert>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>

// input 和 pattern 均借用调用方对象；函数中的迭代必须在二者仍有效时完成。
void print_matches(const std::string& input, const std::regex& pattern, int expected)
{
    int count = 0;
    // 正则迭代器向前寻找匹配，底层范围需要双向迭代器，不能直接用 istream 输入迭代器。
    // 默认构造对象表示结束；递增可能执行下一次搜索，不能用它写入源字符。
    for (std::sregex_iterator position{input.begin(), input.end(), pattern};
         position != std::sregex_iterator{}; ++position) {
        // 解引用得到匹配结果，索引 1 取单词捕获组，索引 0 则还可能包括前导空白。
        std::cout << (*position)[1] << '\n';
        ++count;
    }
    // 计数验证两种模式的匹配差异，不依赖地址或实现内部布局。
    assert(count == expected);
    if (count != expected) throw std::runtime_error{"unexpected match count"};
}

int main()
{
    const std::string input = "aa as; asd ++e^asdf asdfg";
    // 必须先出现空白，所以首词 aa 被漏掉，++e 也不能满足空白后的单词字符要求。
    const std::regex after_space{R"(\s+(\w+))"};
    // 移除空白要求后，按单词字符片段匹配；标点会把 e 和 asdf 分成两项。
    const std::regex words{R"((\w+))"};
    std::cout << "after whitespace:\n";
    print_matches(input, after_space, 3);
    std::cout << "all words:\n";
    print_matches(input, words, 6);

    const std::string csv = "red,green,blue";
    const std::regex comma{","};
    std::cout << "nonmatches:\n";
    // token 迭代器的 -1 选择未匹配区间，逗号因此充当分隔符而不出现在结果中。
    // csv 和 comma 都在循环外定义，保证源文本、字符迭代器及正则对象在整个遍历期间有效。
    for (std::sregex_token_iterator position{csv.begin(), csv.end(), comma, -1};
         position != std::sregex_token_iterator{}; ++position) {
        std::cout << *position << '\n';
    }
}
