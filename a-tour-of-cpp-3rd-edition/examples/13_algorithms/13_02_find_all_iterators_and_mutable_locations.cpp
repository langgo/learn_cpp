/*
文件：examples/13_algorithms/13_02_find_all_iterators_and_mutable_locations.cpp
示例：保存匹配位置并通过迭代器修改元素
作用：找出句子中四个 a 和链表中两个 1 的位置，再通过保存的位置把三个 green 改为 vert，并对照字符指针数。
知识点：
  - 返回的是位置（迭代器），不是匹配元素的副本。
  - 原容器必须还在，保存的位置也必须有效，才能通过结果访问元素。
  - 给 vector 中的 string 赋新值，不会插删 vector 的元素。
  - find 返回 end 说明没找到，不能读取这个末尾位置。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.2，原书第 175—178 页。
*/

#include <cassert>

import std;

// 从头到尾找出等于 value 的所有元素，返回它们的位置；C 要提供 iterator 类型，并支持重复遍历。
// 元素要能与 value 比较；查找过程中不能插删元素，也不能让比较操作修改元素。
// 结果只保存迭代器，不负责保存或释放原元素；原容器销毁或位置失效后，这些结果不能再用。
template<class C, class V>
std::vector<typename C::iterator> find_all(C& container, const V& value)
{
    std::vector<typename C::iterator> positions;
    for (auto position = container.begin(); position != container.end(); ++position)
        if (*position == value) positions.push_back(position);
    return positions;
}

int main()
{
    std::string text{"Mary had a little lamb"};
    const auto positions = find_all(text, 'a');

    assert(positions.size() == 4);

    std::cout << "a positions:";

    for (auto position : positions) {
        assert(*position == 'a');
        std::cout << ' ' << std::distance(text.begin(), position);
    }

    std::cout << '\n';

    assert(std::ranges::find(text, 'z') == text.end());

    std::list<int> numbers{1, 2, 3, 1, -11, 2};
    const auto ones = find_all(numbers, 1);

    assert(ones.size() == 2);

    std::vector<std::string> colors{"red", "blue", "green", "green", "orange", "green"};

    // 这里只改每个 string 的内容，没有插删 vector 元素，所以找到的位置仍然可用。
    for (auto position : find_all(colors, std::string{"green"})) *position = "vert";

    for (const auto& color : colors) std::cout << color << '\n';

    std::vector<std::ranges::range_value_t<std::string>*> pointers;

    // 保存字符地址以后不再改变 text 的长度，避免字符串换用另一块存储后旧地址不能再用。
    for (char& character : text)
        if (character == 'a') pointers.push_back(std::addressof(character));
    assert(pointers.size() == positions.size());

    std::cout << "list matches=" << ones.size() << " pointer matches=" << pointers.size() << '\n';
}
