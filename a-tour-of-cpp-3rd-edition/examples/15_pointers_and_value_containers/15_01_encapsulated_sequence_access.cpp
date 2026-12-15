/*
文件：examples/15_pointers_and_value_containers/15_01_encapsulated_sequence_access.cpp
示例：由 vector 管理序列并计算元素总和
作用：创建含 1、2、3 的序列，追加 4，再核对长度为 4、总和为 10。
知识点：
  - vector 保存元素和长度，对象销毁时自动释放自己使用的内存。
  - accumulate 从首项加到末项，保存中间结果的类型由初值决定。
  - push_back 可能换一块更大的内存，原来的迭代器、指针和引用随后可能不能使用。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.1（Introduction）；书页 195。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

int main()
{
    // vector 自己保存元素和长度，并在销毁时释放内存。
    std::vector<int> values{1, 2, 3};

    // 追加元素可能让 vector 换一块内存；这里在追加后才取得迭代器，避开旧地址失效的问题。
    values.push_back(4);

    // 从整数 0 开始，所有中间结果都保存在 int 中；本例的和不会超出 int 范围。
    const int total = std::accumulate(values.begin(), values.end(), 0);

    assert(values.size() == 4 && total == 10);

    std::cout << "size=" << values.size() << " sum=" << total << '\n';
}
