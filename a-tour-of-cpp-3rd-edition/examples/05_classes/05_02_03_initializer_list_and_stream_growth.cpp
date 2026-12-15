/*
文件：examples/05_classes/05_02_03_initializer_list_and_stream_growth.cpp
示例：列表构造与按输入增长的序列值
作用：用五个数字创建序列，再从输入追加三个 double，遇到 stop 后结束读取并返回新序列。
知识点：
  - 构造函数把列表元素复制进 vector，不保存临时列表的地址。
  - 每次读取成功才追加，EOF 或格式错误结束循环，并保留流的失败状态。
  - 返回的序列自己保存元素，不能用局部序列的引用作为结果。
背景与标准：
  对应《A Tour of C++》第三版 §5.2.3；书内第 58 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class NumberSequence {
public:
    NumberSequence() = default;

    // initializer_list 只提供临时列表的只读访问，vector 把元素复制进自己长期保存的存储。
    NumberSequence(std::initializer_list<double> values) : elements_{values} {}

    void push_back(double value) { elements_.push_back(value); }

    std::size_t size() const noexcept { return elements_.size(); }

    double operator[](std::size_t index) const { return elements_.at(index); }

private:
    std::vector<double> elements_;
};

// 读取后返回一个保存着元素的新序列；EOF 或格式错误结束循环，流抛出的异常交给调用者。
NumberSequence read_numbers(std::istream& input) {
    NumberSequence result;

    // 只追加成功读取的值；格式错误和 EOF 都终止循环。
    for (double value; input >> value;) { 
        result.push_back(value);
    }
    return result;
}

int main() {
    const NumberSequence listed{1, 2, 3, 4, 5};
    std::istringstream input{"1.5 2.5 3.5 stop"};
    const auto numbers = read_numbers(input);

    assert(listed.size() == 5 && numbers.size() == 3);

    std::cout << "listed=" << listed.size() << ", read=" << numbers.size() << '\n';
    std::cout << "last=" << numbers[2] << ", format failure=" << std::boolalpha << input.fail() << '\n';
}
