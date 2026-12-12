// 对应《A Tour of C++》§11.1（Introduction）；原书第 117 页。
// 重点：组合小型标准库组件，展示类型推导、成员访问和值交换。

#include <cassert>
#include <iostream>
#include <utility>

int main()
{
    // make_pair 推导出 pair<int,int>。
    auto values = std::make_pair(7, 3);
    // swap 交换成员值，不改变 pair 类型。
    std::swap(values.first, values.second);
    // 检查值，不依赖地址或成员布局。
    assert(values.first == 3 && values.second == 7);
    std::cout << values.first << ' ' << values.second << '\n';
}
