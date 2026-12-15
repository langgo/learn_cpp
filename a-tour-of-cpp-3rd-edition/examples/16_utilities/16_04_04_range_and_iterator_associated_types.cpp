/*
文件：examples/16_utilities/16_04_04_range_and_iterator_associated_types.cpp
示例：查询范围和迭代器的元素类型，只对 int 元素求和
作用：核对 vector<int> 的范围值类型和迭代器值类型，区分 vector<bool> 的代理访问，并对 2、3、5 求和。
知识点：
  - range_value_t 查询范围的元素类型，iter_value_t 查询迭代器读出的值类型。
  - 元素值类型和 *it 得到的类型可能不同：*it 可能得到引用，也可能得到代理对象。
  - input_range 和 same_as 检查能否遍历及元素类型，不检查相加会不会溢出。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.4.4（Associated Types）；书页 222。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

// 遍历元素值类型为 int 的范围，函数返回后不保存它的引用。
// 从零开始相加，每一步结果都不能超出 int 范围；类型条件不会检查这一点。
template<std::ranges::input_range Range>
requires std::same_as<std::ranges::range_value_t<Range>, int>
int total(Range&& values)
{
    int result = 0;

    for (int value : values) result += value;
    return result;
}

int main()
{
    using Range = std::vector<int>;
    using Iterator = std::ranges::iterator_t<Range>;

    static_assert(std::same_as<std::ranges::range_value_t<Range>, int>);
    static_assert(std::same_as<std::iter_value_t<Iterator>, int>);

    // vector<bool> 的访问是代理，value type 仍然是 bool。
    static_assert(std::same_as<std::ranges::range_value_t<std::vector<bool>>, bool>);

    Range values{2, 3, 5};

    // 传入这个 vector 时直接使用原容器，遍历读取，不复制 vector。
    const int result = total(values);

    assert(result == 10);

    std::cout << "total=" << result << " first=" << *values.begin() << '\n';
}
