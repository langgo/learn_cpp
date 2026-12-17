/*
文件：examples/19_history_and_compatibility/19_01_04_resource_safe_style_and_container_ownership.cpp
示例：让 vector 管理存储，复制出独立容器
作用：向含三个整数的 vector 追加 4，再复制容器，检查大小为 4、末元素为 4。
知识点：
  - vector 自己保存元素，并在析构时释放存储。
  - 复制容器得到独立的一份元素，修改副本不会改变原值，这叫值语义。
  - 标准允许手工分配，但能直接用容器时，就让容器负责释放。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.1.4（Standards and Style）；原书第 261 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

int main()
{
    // 标准允许手写 new；能用容器或智能指针时，就让这些对象负责释放。
    std::vector<int> values{1, 2, 3}; // vector 已经负责保存和释放元素，不必再套一个智能指针。
    values.push_back(4);

    // copy 保存另一份元素，修改其中一个容器不会影响另一个容器的元素。
    const auto copy = values;

    assert(copy.size() == 4 && copy.back() == 4);

    std::cout << "owned_values=" << values.size() << " copied_values=" << copy.size() << '\n';
}
