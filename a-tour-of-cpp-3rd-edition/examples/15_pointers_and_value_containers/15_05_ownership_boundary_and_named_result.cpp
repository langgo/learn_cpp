/*
文件：examples/15_pointers_and_value_containers/15_05_ownership_boundary_and_named_result.cpp
示例：用只读 span 汇总数据并用命名结构返回结果
作用：对 2、3、5 求和并返回总数与项数，用 unique_ptr 保存总和，再借用引用将它增加为 11。
知识点：
  - span<const int> 只读取已有整数，不负责释放，也不能通过它改动整数。
  - Summary 返回总和与项数两个独立的数值，不再依赖输入数组。
  - unique_ptr 负责删除结果对象，int& 参数只用来修改这个对象。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.5（Advice）；书页 212。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

// 保存总和与项数两个独立数值，不再依赖输入数组。
struct Summary { int total; std::size_t count; };

// 读取传入的整数，返回总和与项数；相加的每一步结果都不能超出 int 范围。
Summary summarize(std::span<const int> values)
{
    int total = 0;
    for (int value : values) total += value;
    return {total, values.size()};
}

// 把传入的整数加一，不负责释放它；原值必须小于 int 的最大值。
void increase(int& value) { ++value; }

int main()
{
    std::vector<int> values{2, 3, 5};

    // Summary 保存的是两个数；函数返回后，这两个结果不再依赖 span 或 vector 的内存。
    const auto result = summarize(values);
    auto owner = std::make_unique<int>(result.total);

    // increase 只修改 owner 指向的整数，不复制 owner，也不接管删除责任。
    increase(*owner);

    assert(result.count == 3 && *owner == 11);

    std::cout << "total=" << result.total << " count=" << result.count
              << " borrowed update=" << *owner << '\n';
}
