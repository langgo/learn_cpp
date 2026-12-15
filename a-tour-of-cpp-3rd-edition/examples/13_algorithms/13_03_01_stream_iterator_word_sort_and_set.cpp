/*
文件：examples/13_algorithms/13_03_01_stream_iterator_word_sort_and_set.cpp
示例：用流迭代器连接输入、算法与输出
作用：先输出问候语，再读取五个单词。分别用 vector 排序去重和 set 收集，检查两种做法都输出同样的三行。
知识点：
  - 给 *out 赋值才会写入流，++out 本身不输出内容。
  - 输入流迭代器逐次读取，默认构造的迭代器代表输入结束。
  - vector 先排序再去相邻重复；set 插入时就按比较器排好并去重。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.3.1，原书第 179—181 页。
*/

#include <cassert>

import std;

int main()
{
    std::ostream_iterator<std::string> greeting{std::cout};
    *greeting = "Hello, ";

    // ++greeting 不会输出文字；给 *greeting 赋字符串时才会写到 cout。
    ++greeting;
    *greeting = "world!\n";
    std::istringstream input{"pear apple pear banana apple"};

    // 默认迭代器代表结束，不连接输入流；连接 input 的迭代器一创建就读取第一个单词。
    std::vector<std::string> words{std::istream_iterator<std::string>{input},
                                   std::istream_iterator<std::string>{}};
    assert(input.eof());

    std::ranges::sort(words);
    std::ostringstream vector_output;
    std::ranges::unique_copy(words, std::ostream_iterator<std::string>{vector_output, "\n"});
    std::istringstream second_input{"pear apple pear banana apple"};

    // set 直接按字符串顺序收集单词，相同单词只留一份，所以输出与前面的排序去重一致。
    const std::set<std::string> unique_words{std::istream_iterator<std::string>{second_input},
                                             std::istream_iterator<std::string>{}};
    std::ostringstream set_output;
    std::ranges::copy(unique_words, std::ostream_iterator<std::string>{set_output, "\n"});

    assert(vector_output.str() == set_output.str());
    assert(vector_output.str() == "apple\nbanana\npear\n");

    std::cout << vector_output.str();
}
