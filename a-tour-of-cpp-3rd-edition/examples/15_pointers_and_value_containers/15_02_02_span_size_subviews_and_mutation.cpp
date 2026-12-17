/*
文件：examples/15_pointers_and_value_containers/15_02_02_span_size_subviews_and_mutation.cpp
示例：通过 span 子视图修改数组的局部区间
作用：把四元素数组的中间两项清零，再把动态序列的现有元素清零，用只读 span 显示数组两端未变。
知识点：
  - span 一起传递首地址和元素个数，只使用现有数据，不负责释放它们。
  - subspan 指向原数组的一部分，不复制元素；通过它写入会改动原数组。
  - span<const int> 只能用来读取元素，原数组仍可能由其他代码修改。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.2.2（span）；书页 200。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

// 把传入的现有元素改为零，不改变原容器的大小或容量。
// 调用期间原数据必须还在，地址也不能失效；没有元素时不写入。
void clear_values(std::span<int> values)
{
    for (int& value : values) value = 0; // span 把长度和指针一起传递。
}

// 把第 2、3 个元素改为零；values 至少要有三个能修改的元素。
// 函数只使用原数据，不负责释放，也不会检查元素个数。
void clear_middle(std::span<int> values)
{
    clear_values(values.subspan(1, 2));
}

int main()
{
    int raw[]{1, 2, 3, 4};
    clear_middle(raw); // 由数组推导长度，不手写元素个数。
    std::vector<int> dynamic{5, 6};

    clear_values(dynamic);

    // read_only 直接读取 raw，因此能看到刚才清零后的值；它自己不能修改元素。
    std::span<const int> read_only{raw};

    assert(read_only.size() == 4 && raw[0] == 1 && raw[3] == 4);

    for (int value : read_only) std::cout << value << ' ';
    std::cout << "dynamic=" << dynamic[0] << ',' << dynamic[1] << '\n';
}
