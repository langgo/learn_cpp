// 对应《A Tour of C++》§11.6.1（iterator_traits）；原书第 128 页。
// 重点：以 iterator_traits 查询迭代器类别，通过标签分派选择排序实现。

#include <algorithm>
#include <cassert>
#include <forward_list>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

// iterator_traits 也支持裸指针，不要求 Iter 声明 value_type。
template<typename Iter>
using ValueType = typename std::iterator_traits<Iter>::value_type;

// 类别是编译期信息，无需遍历试探。
template<typename Iter>
using IteratorCategory = typename std::iterator_traits<Iter>::iterator_category;

template<typename Iter>
// 随机访问迭代器可以直接交给 std::sort。
void sort_helper(Iter begin, Iter end, std::random_access_iterator_tag)
{
    std::cout << "random-access\n";
    std::sort(begin, end);
}

template<typename Iter>
// 前向迭代器不能随机跳转，先复制到连续存储。
void sort_helper(Iter begin, Iter end, std::forward_iterator_tag)
{
    std::cout << "forward via vector\n";
    // 临时 vector 要求元素可复制、可排序。
    std::vector<ValueType<Iter>> values(begin, end);
    std::sort(values.begin(), values.end());
    // 复制回相同长度的原范围，要求元素可赋值。
    std::copy(values.begin(), values.end(), begin);
}

template<typename Container>
void sort_range(Container& container)
{
    using Iter = typename Container::iterator;
    // 类别标签选择重载；双向标签也能匹配前向分支。
    sort_helper(container.begin(), container.end(), IteratorCategory<Iter>{});
}

int main()
{
    std::vector<std::string> vector{"red", "blue", "green"};
    std::forward_list<int> list{3, 1, 2};
    sort_range(vector);
    // 本例展示通用分派；forward_list 另有成员 sort。
    sort_range(list);
    // 检查两种结果有序，不据此推断成本相同。
    assert(std::is_sorted(vector.begin(), vector.end()));
    assert(std::is_sorted(list.begin(), list.end()));
    for (int value : list) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}
