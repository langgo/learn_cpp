// 对应《A Tour of C++》第三版 §8.2.1，书第 104 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：使用概念。
#include <cassert>
import std;

template<typename T, typename U = T>
concept Number = std::movable<T> && requires(T& value, const T& copy, const U& other) {
    { value + other } -> std::convertible_to<T>;
    { value - other } -> std::convertible_to<T>;
    { value * other } -> std::convertible_to<T>;
    { value / other } -> std::convertible_to<T>;
    { value += other } -> std::same_as<T&>;
    { value -= other } -> std::same_as<T&>;
    { value *= other } -> std::same_as<T&>;
    { value /= other } -> std::same_as<T&>;
    { value = copy } -> std::same_as<T&>;
    { value = 0 } -> std::same_as<T&>;
};

template<typename T, typename U = T>
concept Arithmetic = Number<T, U> && Number<U, T>;

template<typename Seq, typename Num>
concept Summable = std::ranges::input_range<const Seq> && std::movable<Num>
    && Arithmetic<Num, std::ranges::range_value_t<const Seq>>
    && requires(Num& result, std::ranges::iterator_t<const Seq>& position) {
        { result += *position } -> std::same_as<Num&>;
    };

template<typename Seq, typename Num> requires Summable<Seq, Num>
Num sum(const Seq& sequence, Num result)
{
    // CPO 与约束一致；保留解引用结果的实际值类别，不假设其一定是 value_type&。
    auto iterator = std::ranges::begin(sequence);
    const auto sentinel = std::ranges::end(sequence);
    for (; iterator != sentinel; ++iterator) result += *iterator;
    return result;
}

int main()
{
    static_assert(Summable<std::vector<int>, double>);
    static_assert(!Summable<std::vector<std::string>, double>);
    static_assert(!Summable<std::vector<int*>, int>);
    static_assert(Summable<std::vector<std::complex<double>>, std::complex<double>>);
    std::vector<int> values{1, 2, 3};
    std::vector<std::complex<double>> complex_values{{1, 2}, {3, 4}};
    const auto integer_result = sum(values, 0);
    const auto complex_result = sum(complex_values, std::complex<double>{});
    assert(integer_result == 6);
    std::cout << "integer=" << integer_result << " complex=" << complex_result << '\n';
}
