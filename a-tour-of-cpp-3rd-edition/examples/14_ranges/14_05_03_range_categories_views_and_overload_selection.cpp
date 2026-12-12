// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.5.3，原书第 193—194 页。
#include <cassert>
import std;

template<std::ranges::input_range R>
long sum_range(R&& range)
{
    std::cout << "input path\n";
    long sum = 0;
    for (auto value : range) sum += value;
    return sum;
}
template<std::ranges::random_access_range R>
long sum_range(R&& range)
{
    std::cout << "random access path\n";
    long sum = 0;
    auto position = std::ranges::begin(range);
    const auto count = std::ranges::distance(range);
    for (std::ranges::range_difference_t<R> index = 0; index < count; ++index) sum += position[index];
    return sum;
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<int> list{1, 2, 3};
    static_assert(std::ranges::contiguous_range<decltype(vector)>);
    static_assert(std::ranges::common_range<decltype(list)>);
    static_assert(std::ranges::output_range<decltype(vector), int>);
    const auto first = sum_range(vector);
    const auto second = sum_range(list);
    assert(first == 6 && second == 6);
    auto odd = vector | std::views::filter([](int value) { return value % 2 != 0; });
    static_assert(std::ranges::view<decltype(odd)>);
    static_assert(!std::ranges::random_access_range<decltype(odd)>);
    static_assert(!std::ranges::sized_range<decltype(odd)>);
    const auto selected = sum_range(odd);
    assert(selected == 4);
    std::cout << "sums=" << first << ' ' << second << ' ' << selected << '\n';
}
