/*
文件：examples/13_algorithms/13_03_iterator_categories_and_container_interfaces.cpp
示例：按迭代器能力选择访问方式
作用：分别从 vector 和 list 取得 Piet 的第三个字符 e，并检查它们支持哪些访问方式，以及数组的迭代器类型。
知识点：
  - vector 能直接跳到指定位置，元素还连续存放在内存中。
  - list 能前进或后退，但要一步步走，不能用 +2 跳过去。
  - ranges::iterator_t 可以取得数组的迭代器类型，即使数组没有 iterator 成员。
  - 从 const 容器取得的迭代器只能读取元素。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.3，原书第 178—179 页。
*/

#include <cassert>

import std;

int main()
{
    std::vector<char> contiguous{'P', 'i', 'e', 't'};
    std::list<char> linked{'P', 'i', 'e', 't'};

    static_assert(std::contiguous_iterator<decltype(contiguous.begin())>);
    static_assert(std::bidirectional_iterator<decltype(linked.begin())>);
    static_assert(!std::random_access_iterator<decltype(linked.begin())>);

    // 数组没有名为 iterator 的成员类型；iterator_t 仍能得到遍历数组所用的 int*。
    using ArrayIterator = std::ranges::iterator_t<int[3]>;

    static_assert(std::same_as<ArrayIterator, int*>);

    auto vector_position = contiguous.begin() + 2;
    auto list_position = linked.begin();

    // 对 list 迭代器调用 advance 要走两步；vector 迭代器用 +2 能直接到达目标位置，这就是随机访问。
    std::advance(list_position, 2);

    assert(*vector_position == 'e' && *list_position == 'e');

    std::cout << "vector=" << *vector_position << " list=" << *list_position << '\n';

    // read_only 引用 const 容器，所以通过它的 begin 只能读取字符。
    const auto& read_only = contiguous;

    static_assert(std::same_as<decltype(*read_only.begin()), const char&>);

    std::cout << "array iterator is pointer=" << std::boolalpha
              << std::is_pointer_v<ArrayIterator> << '\n';
}
