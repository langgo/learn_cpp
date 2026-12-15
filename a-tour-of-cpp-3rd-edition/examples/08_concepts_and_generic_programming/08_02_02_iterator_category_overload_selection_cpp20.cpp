/*
文件：examples/08_concepts_and_generic_programming/08_02_02_iterator_category_overload_selection_cpp20.cpp
示例：迭代器概念包含关系与重载选择
作用：为 vector 选择随机访问前进，为 list 选择逐步前进，并验证最终指向的元素。
知识点：
  - 随机访问迭代器也满足前向迭代器要求，所以可以在两个候选中选择更具体的随机访问版本。
  - 同时满足候选约束时，包含关系让更受约束的重载优先。
  - 前向版本只支持非负距离，随机访问版本使用偏移操作。
背景与标准：
  对应《A Tour of C++》第三版 §8.2.2，书第 106 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：基于概念的重载。
*/

#include <cassert>

import std;

// 向前移动指定步数；步数为负就抛 invalid_argument，非负步数也不能越过有效序列范围。
template<std::forward_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    if (distance < 0) throw std::invalid_argument{"negative forward distance"};

    // 前向路径通过反复递增迭代器实现位移。
    while (distance > 0) { ++position; --distance; }

    std::cout << "forward\n";
}

// 可以前进或后退，但新位置必须还在同一个序列的有效范围内；本函数不会检查是否越界。
// random_access_iterator 已包含 forward_iterator 的要求，所以两者都能用时，优先选择这个要求更多的重载。
template<std::random_access_iterator Iter>
void advance_position(Iter& position, std::iter_difference_t<Iter> distance)
{
    position += distance;

    std::cout << "random access\n";
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<int> list{4, 5, 6};
    auto vector_position = vector.begin();
    auto list_position = list.begin();
    advance_position(vector_position, 2);

    // list 迭代器支持双向遍历但不是随机访问，因此它只匹配这里的 forward 候选。
    advance_position(list_position, 1);

    assert(*vector_position == 3 && *list_position == 5);

    std::cout << *vector_position << ' ' << *list_position << '\n';
}
