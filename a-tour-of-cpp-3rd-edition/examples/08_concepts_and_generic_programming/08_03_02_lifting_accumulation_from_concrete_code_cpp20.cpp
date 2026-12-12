// 对应《A Tour of C++》第三版 §8.3.2，书第 112 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：用模板抽象。
#include <cassert>
import std;

template<typename T>
concept Scalar = std::integral<T> || std::floating_point<T>;

double concrete_sum(const std::vector<int>& values)
{
    double result = 0;
    for (int value : values) result += value;
    return result;
}

template<typename Iter, typename Val>
concept Accumulation = std::forward_iterator<Iter> && Scalar<std::iter_value_t<Iter>>
    && Scalar<Val> && std::movable<Val>
    && requires(Val& result, Iter& position) {
        { result += *position } -> std::same_as<Val&>;
    };

template<typename Iter, typename Val> requires Accumulation<Iter, Val>
Val accumulate_values(Iter first, Iter last, Val result)
{
    for (; first != last; ++first) result += *first;
    return result;
}

template<typename R, typename Val>
    requires std::ranges::forward_range<const R>
        && Accumulation<std::ranges::iterator_t<const R>, Val>
Val accumulate_values(const R& values, Val result)
{
    auto position = std::ranges::begin(values);
    const auto sentinel = std::ranges::end(values);
    // CPO 与约束使用同一接口，解引用结果保留其真实值类别。
    for (; position != sentinel; ++position) result += *position;
    return result;
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<double> list{0.5, 1.5};
    const auto concrete = concrete_sum(vector);
    const auto iterator_result = accumulate_values(vector.begin(), vector.end(), 0);
    const auto range_result = accumulate_values(vector, 10);
    const auto continued = accumulate_values(list, concrete);
    assert(iterator_result == 6 && range_result == 16);
    // 浮点输出核对本次结果，不用精确相等断言。
    std::cout << "concrete=" << concrete << " iterator=" << iterator_result << '\n';
    std::cout << "range with initial=" << range_result << " continued=" << continued << '\n';
}
