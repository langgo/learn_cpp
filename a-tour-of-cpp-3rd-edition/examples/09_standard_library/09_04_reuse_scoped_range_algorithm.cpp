/*
文件：examples/09_standard_library/09_04_reuse_scoped_range_algorithm.cpp
示例：排序后读取最小的整数
作用：把 9、2、5 按升序排列，检查并输出第一个元素 2。
知识点：
  - ranges::sort 默认把整数按从小到大的顺序排列。
  - 非空容器排成升序后，第一个元素就是最小值。
  - 写出 std::ranges::sort，能明确选择标准库的范围排序接口。
背景与标准：
  对应《A Tour of C++》第三版 §9.4；原书第 124—124 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    std::vector<int> values{9, 2, 5};

    // 写出完整名字，明确调用的是范围排序；改用头文件构建时，还要包含对应的头文件。
    std::ranges::sort(values);

    // 容器非空且已排成升序，第一个元素应是最小值 2。
    assert(values.front() == 2);

    std::cout << "standard library minimum: " << values.front() << '\n';
}
