/*
文件：examples/06_essential_operations/06_05_03_iterator_navigation_and_unique_pointer_access.cpp
示例：随机访问迭代器与独占指针的访问运算
作用：移动迭代器并计算同一序列内的距离，再转移单对象所有权并访问独占数组。
知识点：
  - vector 迭代器可以前进、后退和计算距离；unique_ptr 用 *、-> 或数组下标访问数据。
  - 移动迭代器不能越过有效序列范围；end 是停止位置，不能读取它指向的值。
  - unique_ptr 单对象与数组形式提供不同的访问接口。
背景与标准：
  对应《A Tour of C++》第三版 §6.5.3；书内第 84 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

struct Item { int value; };

int main() {
    std::vector<Item> items{{10}, {20}, {30}};
    auto it = items.begin();
    ++it; it += 1; --it; // 随机访问迭代器支持这些导航操作。

    assert(it->value == 20 && (*it).value == 20 && it[1].value == 30);

    // 这两个位置都在同一个 vector 中，相减得到间隔的元素数；不能拿不同容器的位置相减。
    const auto distance = (it + 1) - items.begin();
    it -= 1;

    assert(distance == 2 && it->value == 10);

    std::cout << "iterator=" << it->value << ", distance=" << distance << '\n';

    auto owner = std::make_unique<Item>(Item{42});
    auto target = std::move(owner); // unique_ptr 明确保证移动后源为空。

    assert(!owner && target->value == 42 && (*target).value == 42);

    // 数组版 unique_ptr 用下标读写，析构时调用 delete[]；下标超出数组范围不会自动报错。
    auto array = std::make_unique<int[]>(2);
    array[0] = 7; array[1] = 8;

    std::cout << "owned=" << target->value << ", array=" << array[0] << ',' << array[1] << '\n';
}
