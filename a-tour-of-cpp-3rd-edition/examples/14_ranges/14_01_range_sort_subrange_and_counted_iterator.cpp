// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.1，原书第 185—186 页。
#include <cassert>
import std;

template<std::ranges::random_access_range R>
    requires std::sortable<std::ranges::iterator_t<R>>
void my_sort(R& range)
{
    // 使用 ranges CPO 处理符合要求的异型哨兵，不假定范围有成员 begin/end。
    std::ranges::sort(range);
}

int main()
{
    std::vector<int> values{4, 1, 3, 2};
    my_sort(values);
    assert(std::ranges::is_sorted(values));
    auto first_three = std::ranges::subrange{
        std::counted_iterator{values.begin(), 3}, std::default_sentinel};
    assert(std::ranges::distance(first_three) == 3);
    for (int value : first_three) std::cout << value << '\n';
    auto last_two = std::ranges::subrange{values.begin() + 2, values.end()};
    assert(std::ranges::distance(last_two) == 2);
    std::cout << "last two=" << *last_two.begin() << ' ' << *(last_two.begin() + 1) << '\n';
}
