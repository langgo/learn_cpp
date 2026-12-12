// 最低标准：C++11
// 对应《A Tour of C++》§10.4，原书第 112—113 页。
// 流迭代器把单遍输入和输出接入容器与算法。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main()
{
    std::ostringstream greeting;
    // 输出迭代器保存输出流；对 *writer 赋值会写流，不是改写一个容器元素。
    std::ostream_iterator<std::string> writer{greeting};
    *writer = "Hello, ";
    // ostream_iterator 的递增没有效果，只是满足算法统一的输出迭代器操作形式。
    ++writer;
    *writer = "world!\n";
    assert(greeting.str() == "Hello, world!\n");
    std::cout << greeting.str();

    // 用内存流验证书中的文件流流程，输入固定，运行无需交互。
    const std::string words{"pear apple pear banana apple"};
    std::istringstream vector_input{words};
    // 这是迭代器范围构造；输入迭代器读取空白分隔的字符串，默认迭代器表示结束。
    // 输入是单遍的，推进会消费流；不能把它当作能任意回退的容器位置。
    std::vector<std::string> buffer{
        std::istream_iterator<std::string>{vector_input},
        std::istream_iterator<std::string>{}
    };
    // 先排序使相等字符串相邻；unique_copy 自身不会寻找非相邻的重复词。
    std::sort(buffer.begin(), buffer.end());
    std::ostringstream vector_output;
    // 输出流无需预先存在可覆盖的容器元素；分隔参数让每个输出词后都带有换行。
    std::unique_copy(buffer.begin(), buffer.end(),
                     std::ostream_iterator<std::string>{vector_output, "\n"});

    // 重新建立独立输入流，避免重复使用已消费到末尾的单遍输入。
    std::istringstream set_input{words};
    // set 在接收时保留按比较关系有序且唯一的键，随后只需 copy，不必再排序去重。
    const std::set<std::string> unique_words{
        std::istream_iterator<std::string>{set_input},
        std::istream_iterator<std::string>{}
    };
    std::ostringstream set_output;
    std::copy(unique_words.begin(), unique_words.end(),
              std::ostream_iterator<std::string>{set_output, "\n"});
    // 比较两条处理路径的完整文本，包括分隔符；这不证明两者性能相同。
    assert(vector_output.str() == set_output.str());
    // 固定输入读至 EOF 是正常结束，末次提取可同时设置 failbit；输出失败仍要报告。
    if (!vector_input.eof() || !set_input.eof() || !vector_output || !set_output)
        return 1;
    std::cout << "vector == set: true\n" << set_output.str();
}
