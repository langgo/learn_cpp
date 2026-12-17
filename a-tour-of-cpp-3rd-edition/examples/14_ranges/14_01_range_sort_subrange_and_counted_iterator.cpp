/*
文件：examples/14_ranges/14_01_range_sort_subrange_and_counted_iterator.cpp
示例：按范围排序并构造有限子范围
作用：把 4、1、3、2 排成升序，再分别选出前三项和最后两项，检查长度并输出。
知识点：
  - 范围算法会自己取得 begin/end，不必在调用时重复写首尾位置。
  - subrange 只保存访问位置，不负责保存或释放 vector 的元素。
  - counted_iterator 每前进一步就减小剩余数量，减到零时与 default_sentinel 相等。
  - 能遍历不等于能排序；sort 还要随机访问和可比较、可交换的元素。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §14.1，原书第 185—186 页。
*/

#include <cassert>

import std;

// 函数会重新排列 range；迭代器要能随机访问，元素要满足排序要求，首尾类型可以不同。
template<std::ranges::random_access_range R>
    requires std::sortable<std::ranges::iterator_t<R>>
void my_sort(R& range)
{
    // ranges::sort 会取得合适的 begin/end；不要求 begin/end 是成员函数，末尾哨兵也可以是不同类型。
    std::ranges::sort(range);
}

int main()
{
    std::vector<int> values{4, 1, 3, 2};
    my_sort(values);

    assert(std::ranges::is_sorted(values));

    // 这里取三项，原范围必须至少还有三项；计数结束条件不会另外检查 vector 有没有足够元素。
    auto first_three = std::ranges::subrange{
        std::counted_iterator{values.begin(), 3}, std::default_sentinel};
    assert(std::ranges::distance(first_three) == 3);

    for (int value : first_three) std::cout << value << '\n';

    // 两个子范围都使用 values 的原元素；values 销毁或这些位置失效后，不能再遍历子范围。
    auto last_two = std::ranges::subrange{values.begin() + 2, values.end()};

    assert(std::ranges::distance(last_two) == 2);

    std::cout << "last two=" << *last_two.begin() << ' ' << *(last_two.begin() + 1) << '\n';
}
