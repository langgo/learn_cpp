// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.3.1，原书第 179—181 页。
#include <cassert>
import std;

int main()
{
    std::ostream_iterator<std::string> greeting{std::cout};
    *greeting = "Hello, ";
    ++greeting;
    *greeting = "world!\n";
    std::istringstream input{"pear apple pear banana apple"};
    // 结束迭代器不连接流；首次构造输入迭代器即提取第一个单词。
    std::vector<std::string> words{std::istream_iterator<std::string>{input},
                                   std::istream_iterator<std::string>{}};
    assert(input.eof());
    std::ranges::sort(words);
    std::ostringstream vector_output;
    std::ranges::unique_copy(words, std::ostream_iterator<std::string>{vector_output, "\n"});
    std::istringstream second_input{"pear apple pear banana apple"};
    const std::set<std::string> unique_words{std::istream_iterator<std::string>{second_input},
                                             std::istream_iterator<std::string>{}};
    std::ostringstream set_output;
    std::ranges::copy(unique_words, std::ostream_iterator<std::string>{set_output, "\n"});
    assert(vector_output.str() == set_output.str());
    assert(vector_output.str() == "apple\nbanana\npear\n");
    std::cout << vector_output.str();
}
