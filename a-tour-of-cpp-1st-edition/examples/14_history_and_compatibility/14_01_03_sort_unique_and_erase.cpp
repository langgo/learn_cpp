// 对应《A Tour of C++》§14.1.3（The ISO C++ Standards）；原书第 157 页。
// 用标准容器与算法展示 ISO C++98 的 STL 主线；数据初始化采用 C++11。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

int main()
{
    // 容器自动管理元素和内存；{} 初值列表属于 C++11，不能据此认为 C++98 已有这种语法。
    std::vector<int> values{3, 1, 3, 2, 1};
    // 先排序，让相同整数相邻；默认整数比较满足严格弱序要求。
    std::sort(values.begin(), values.end());
    // unique 只整理相邻重复值并返回新逻辑末尾，不改变 vector 的 size。
    // erase 删除尾部多余元素，才完成容器层面的去重；不要继续使用已失效的尾部迭代器。
    values.erase(std::unique(values.begin(), values.end()), values.end());
    // 检查最终内容，不依赖 sort 采用哪种实现或临时存储方式。
    assert((values == std::vector<int>{1, 2, 3}));
    std::cout << "unique:";
    for (int value : values) std::cout << ' ' << value;
    std::cout << '\n';
}
