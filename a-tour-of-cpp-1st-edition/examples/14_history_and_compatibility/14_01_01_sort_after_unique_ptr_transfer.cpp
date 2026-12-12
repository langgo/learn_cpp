// 对应《A Tour of C++》§14.1.1（Timeline）；原书第 154 页。
// 组合 C++98 的容器/算法与 C++11 的初始化、类型推导和所有权移动。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

int main()
{
    // vector 与 sort 属于 STL；列表初始化和 unique_ptr 来自 C++11。
    // 动态容器立即交给 unique_ptr，作用域结束自动销毁容器及其元素。
    std::unique_ptr<std::vector<int>> owner{new std::vector<int>{3, 1, 2}};
    // std::move 允许 unique_ptr 的移动构造，转移唯一所有权；源 unique_ptr 保证变空。
    auto next_owner = std::move(owner);
    // 通过新所有者访问容器，sort 需要随机访问迭代器；vector 满足这个要求。
    std::sort(next_owner->begin(), next_owner->end());
    // 分别检查所有权转移和排序契约；不能把 unique_ptr 的空状态推广到任意移动后的容器。
    assert(!owner && std::is_sorted(next_owner->begin(), next_owner->end()));
    std::cout << "sorted:";
    for (int value : *next_owner) std::cout << ' ' << value;
    // boolalpha 只控制布尔值显示为 true/false，不影响所有权或排序行为。
    std::cout << " transferred=" << std::boolalpha << !owner << '\n';
}
