// 对应《A Tour of C++》第 3 版 §16.4.4（Associated Types）；书页 222。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
template<std::ranges::input_range Range>
requires std::same_as<std::ranges::range_value_t<Range>, int>
int total(Range&& values)
{
    int result = 0;
    for (int value : values) result += value;
    return result;
}
int main()
{
    using Range = std::vector<int>;
    using Iterator = std::ranges::iterator_t<Range>;
    static_assert(std::same_as<std::ranges::range_value_t<Range>, int>);
    static_assert(std::same_as<std::iter_value_t<Iterator>, int>);
    // vector<bool> 的访问是代理，value type 仍然是 bool。
    static_assert(std::same_as<std::ranges::range_value_t<std::vector<bool>>, bool>);
    Range values{2, 3, 5};
    const int result = total(values);
    assert(result == 10);
    std::cout << "total=" << result << " first=" << *values.begin() << '\n';
}
