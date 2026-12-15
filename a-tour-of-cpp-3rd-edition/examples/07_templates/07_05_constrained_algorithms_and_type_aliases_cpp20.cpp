/*
文件：examples/07_templates/07_05_constrained_algorithms_and_type_aliases_cpp20.cpp
示例：整数领域约束与标准统计算法
作用：通过 vector 别名传入整数序列，使用 Lambda 谓词计算严格大于零的数量。
知识点：
  - integral 让 count_positive 只接受元素类型属于整数类型的 vector。
  - 别名模板简化类型拼写而不改变 vector 的行为。
  - count_if 读取序列并按谓词统计，不修改元素。
背景与标准：
  对应《A Tour of C++》第三版 §7.5，书第 102 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：建议。
*/

#include <cassert>

import std;

template<typename T>
using Values = std::vector<T>;

// 只接受整数类型的元素；把判断是否大于零的 Lambda 传给算法。
template<std::integral T>
std::size_t count_positive(const Values<T>& values)
{
    // 谓词对零返回 false，对正值返回 true；算法的结果是迭代器差值类型的计数。
    const auto result = std::count_if(values.begin(), values.end(), [](T value) { return value > 0; });

    // 符合条件的数量不可能为负，所以这里把计数转换成 size_t 返回。
    return static_cast<std::size_t>(result);
}

int main()
{
    Values<int> values{-1, 0, 2, 4};
    const auto result = count_positive(values);

    assert(result == 2);

    std::cout << "positive=" << result << '\n';
}
