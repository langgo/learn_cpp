// 对应《A Tour of C++》第三版 §8.3，书第 112 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：泛型编程。
#include <cassert>
import std;

template<typename R>
// 检查实际的解引用表达式；代理临时值不能先命名成左值来替代。
concept IntegerRange = std::ranges::input_range<const R>
    && std::integral<std::ranges::range_value_t<const R>>
    && requires(long long& total, std::ranges::iterator_t<const R>& position) {
        { total += *position } -> std::same_as<long long&>;
    };

long long total(const IntegerRange auto& values)
{
    long long result = 0;
    auto position = std::ranges::begin(values);
    const auto sentinel = std::ranges::end(values);
    // CPO 与约束使用同一接口，解引用结果保留其真实值类别。
    for (; position != sentinel; ++position) result += *position;
    return result;
}

int main()
{
    const std::vector<int> vector{1, 2, 3};
    const std::list<int> list{1, 2, 3};
    const auto first = total(vector);
    const auto second = total(list);
    assert(first == 6 && second == first);
    std::cout << "vector=" << first << " list=" << second << '\n';
}
