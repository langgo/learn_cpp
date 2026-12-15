/*
文件：examples/09_standard_library/09_01_library_reuse_with_sort_and_unique.cpp
示例：先排序，再删除重复整数
作用：把 3、1、3、2 排成升序，再去掉重复的 3，检查并输出 1、2、3。
知识点：
  - ranges::sort 直接改变容器中元素的顺序。
  - ranges::unique 把不重复的元素排到前面，返回后面要删除的范围；容器大小还没有变。
  - vector::erase 删除这个尾部范围后，容器才真正变小。
背景与标准：
  对应《A Tour of C++》第三版 §9.1；原书第 119—120 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    std::vector<int> values{3, 1, 3, 2};

    // 先把整数排成升序，让重复值相邻，再用库算法去重。
    std::ranges::sort(values);

    // unique 把不同值放到前面，返回后面要删的范围；erase 之前，容器大小还没变。
    const auto tail = std::ranges::unique(values);
    values.erase(tail.begin(), tail.end());

    assert((values == std::vector<int>{1, 2, 3}));

    for (int value : values) std::cout << value << ' ';
    std::cout << '\n';
}
