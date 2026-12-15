/*
文件：examples/14_ranges/14_05_standard_concepts_constrain_range_operations.cpp
示例：同时约束范围访问和元素类型
作用：检查整数类型、vector 的迭代器和整个范围各自满足的概念，再用只接收整数范围的函数求出 1+2+3=6。
知识点：
  - 类型概念检查元素是什么类型，迭代器概念检查访问位置能做什么，范围概念检查整段数据能怎么遍历。
  - 求和只要从头读一遍，所以 input_range 就够了，不需要随机访问。
  - range_value_t 取得元素值类型，integral 要求它是整数类型。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §14.5，原书第 190—190 页。
*/

#include <cassert>

import std;

// 把整数范围从头到尾加一遍；遍历必须能结束，每一步结果都不能超出 long 的范围。
// input_range 保证可以逐项读，integral 检查值类型是整数；它们都不保证结果不会溢出。
template<std::ranges::input_range R>
    requires std::integral<std::ranges::range_value_t<R>>
long sum_values(R&& range)
{
    long sum = 0;
    for (auto value : range) sum += value;
    return sum;
}

int main()
{
    std::vector<int> values{1, 2, 3};

    static_assert(std::regular<int>);
    static_assert(std::contiguous_iterator<decltype(values.begin())>);
    static_assert(std::ranges::contiguous_range<decltype(values)>);

    // 这些断言分别检查 int、迭代器和 vector 范围，不是在检查同一个对象。
    const auto sum = sum_values(values);

    assert(sum == 6);

    std::cout << "sum=" << sum << '\n';
}
