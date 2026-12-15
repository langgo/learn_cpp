/*
文件：examples/12_containers/12_08_container_operations_and_adaptors.cpp
示例：容器构造接口与队列、栈的访问规则
作用：用两种方式插入键值记录，再把 1、2、3 放进队列、栈和优先队列，比较它们各自先提供哪个值。
知识点：
  - emplace_back 直接把参数交给元素构造函数，扩容时仍可能搬走已有元素。
  - vector 按位置依次比较；遇到首个不同元素就决定大小关系。
  - queue 先提供最早加入的值，stack 先提供最后加入的值，默认 priority_queue 先提供最大值。
  - array 固定元素数，bitset 固定位数。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §12.8，原书第 168—170 页。
*/

#include <cassert>

import std;

int main()
{
    std::vector<std::pair<int, std::string>> entries;
    entries.push_back(std::pair{1, std::string{"copy or move"}});

    // 这里直接用 1 和字符串构造 pair，不用先写一个临时 pair。
    entries.emplace_back(1, "build in place");

    for (const auto& [key, value] : entries)
        std::cout << key << ": " << value << '\n';

    const std::vector<int> left{1, 2}, right{1, 3};

    // 先比第一个位置，都是 1；再比 2 和 3，就能决定 left 小于 right。这叫字典序比较。
    assert((left <=> right) < 0);

    std::deque<int> ends{2};
    ends.push_front(1);
    ends.push_back(3);
    std::queue<int> fifo;
    std::stack<int> lifo;
    std::priority_queue<int> priority;
    for (int value : ends) { fifo.push(value); lifo.push(value); priority.push(value); }

    // 默认优先队列先提供最大值 3；普通队列先提供 1，栈先提供最后放入的 3。
    assert(fifo.front() == 1 && lifo.top() == 3 && priority.top() == 3);

    std::cout << "queue=" << fifo.front() << " stack=" << lifo.top()
              << " priority=" << priority.top() << '\n';

    const std::array<int, 3> fixed{1, 2, 3};
    const std::bitset<4> bits{5};

    assert(fixed.size() == 3 && bits.count() == 2);

    std::cout << "array size=" << fixed.size() << " bits=" << bits << '\n';
}
