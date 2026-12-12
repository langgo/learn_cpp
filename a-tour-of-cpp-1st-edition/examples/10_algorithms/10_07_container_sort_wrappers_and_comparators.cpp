// 最低标准：C++11
// 对应《A Tour of C++》§10.7，原书第 115 页。
// 自有命名空间中的容器级包装不改变底层算法要求。
#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <vector>

// 包装放入自有命名空间，不向 std 添加声明；限定 std::sort 避免递归调用包装。
namespace Estd {
    // 只把整个容器展开成半开范围；仍需随机访问迭代器，不能因此用于 list。
    template<typename Container>
    void sort(Container& container)
    {
        std::sort(container.begin(), container.end());
    }

    // 比较器按值传给算法，要满足严格弱序；命名为 Predicate 不代表可用任意布尔条件。
    template<typename Container, typename Predicate>
    void sort(Container& container, Predicate predicate)
    {
        std::sort(container.begin(), container.end(), predicate);
    }
}

int main()
{
    std::vector<int> values{3, 1, 2};
    // 引用允许算法修改原元素顺序；包装不创建副本，也不改变容器元素数。
    Estd::sort(values);
    assert((values == std::vector<int>{1, 2, 3}));
    for (int value : values)
        std::cout << value << ' ';
    std::cout << '\n';
    // 此次显式传递降序关系；前后断言验证的是完整元素顺序，不是算法稳定性或速度。
    Estd::sort(values, std::greater<int>{});
    assert((values == std::vector<int>{3, 2, 1}));
    for (int value : values)
        std::cout << value << ' ';
    std::cout << '\n';
}
