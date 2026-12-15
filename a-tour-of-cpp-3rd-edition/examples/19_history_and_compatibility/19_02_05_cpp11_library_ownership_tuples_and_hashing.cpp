/*
文件：examples/19_history_and_compatibility/19_02_05_cpp11_library_ownership_tuples_and_hashing.cpp
示例：保存共享对象、组合结果，再检查弱引用
作用：用 shared_ptr 保存三个整数，把末元素存入散列表；再用 tuple 保存值和大小，释放最后一个强引用后检查弱引用过期。
知识点：
  - shared_ptr 共同负责释放对象，weak_ptr 只观察，不让对象多活一段时间。
  - unordered_map 按键查值，不能依赖它的遍历顺序。
  - tuple 保存数值副本，原 array 被销毁后仍能读取这两个数。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2.5（C++11 Standard-Library Components）；原书第 265 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

int main()
{
    auto owner = std::make_shared<std::array<int, 3>>(std::array<int, 3>{{1, 2, 3}});
    std::weak_ptr<std::array<int, 3>> observer = owner;
    std::unordered_map<int, int> values;
    values.emplace(1, owner->back());

    // tuple 保存末元素和大小这两个数的副本；array 销毁后它们仍然有效。
    auto result = std::make_tuple(values.at(1), owner->size());

    assert(std::get<0>(result) == 3 && std::get<1>(result) == 3);

    // owner 是最后一个 shared_ptr，reset 后 array 被销毁；weak_ptr 保留的控制块仍能报告对象已过期。
    owner.reset(); // weak_ptr 不阻止对象销毁。

    assert(observer.expired());

    std::cout << "value=" << std::get<0>(result) << " size=" << std::get<1>(result)
              << " expired=" << std::boolalpha << observer.expired() << '\n';
}
