// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5，原书第 190—190 页。
#include <cassert>
import std;

template<std::ranges::input_range R>
    requires std::integral<std::ranges::range_value_t<R>>
long sum_values(R&& range)
{
    long sum = 0;
    for (auto value : range) sum += value;
    return sum;
}

int main()
{
    std::vector<int> values{1, 2, 3};
    static_assert(std::regular<int>);
    static_assert(std::contiguous_iterator<decltype(values.begin())>);
    static_assert(std::ranges::contiguous_range<decltype(values)>);
    // 三类概念分别约束元素类型、访问位置和完整输入范围。
    const auto sum = sum_values(values);
    assert(sum == 6);
    std::cout << "sum=" << sum << '\n';
}
