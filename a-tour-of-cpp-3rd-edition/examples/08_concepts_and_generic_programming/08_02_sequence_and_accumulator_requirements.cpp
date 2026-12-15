/*
文件：examples/08_concepts_and_generic_programming/08_02_sequence_and_accumulator_requirements.cpp
示例：未写成概念的序列与累加器要求
作用：用同一个累加模板处理 vector 和 list，并将前一次结果作为后一次初值。
知识点：
  - 没有写 concept，函数仍要求能遍历序列并执行 result += element。
  - 范围遍历与 += 决定函数体需要的接口。
  - 初值同时选择累加器类型和累加起点。
背景与标准：
  对应《A Tour of C++》第三版 §8.2，书第 104 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：概念。
*/

#include <cassert>

import std;

// const 序列必须能遍历，result += 元素必须能编译，最后也必须能创建 Value 返回结果。
// 没有把这些要求写成概念；传入的类型做不到时，会在生成这个类型的具体函数时编译失败。
template<typename Sequence, typename Value>
Value sum(const Sequence& sequence, Value result)
{
    for (const auto& element : sequence) result += element;
    return result;
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<int> list{4, 5};
    const int first = sum(vector, 0);

    // 起点是已算出的 6，而非固定从零开始，所以第二次结果包含两段序列的总和。
    const int second = sum(list, first);

    assert(first == 6 && second == 15);

    std::cout << "vector=" << first << " list with initial=" << second << '\n';
}
