/*
文件：examples/08_concepts_and_generic_programming/08_02_01_related_numeric_ranges_and_accumulators_cpp20.cpp
示例：数值类型关系与实际解引用的累加约束
作用：在编译期接受整数及复数累加，拒绝字符串与指针组合，再输出有效序列的总和。
知识点：
  - requires 检查能不能执行这些运算，还检查运算结果是什么类型，不会真的计算数值。
  - Arithmetic 检查两个类型之间双向的数值操作。
  - Summable 一起检查 const 序列、元素类型和累加器，并直接检查 result += *position。
  - 约束检查运算能力，不保证每个数值都避免溢出或除零。
背景与标准：
  对应《A Tour of C++》第三版 §8.2.1，书第 104 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：使用概念。
*/

#include <cassert>

import std;

// 检查能否移动、计算和转换类型；不检查实际数值是否溢出，也不保证转换后精度不变。
template<typename T, typename U = T>
concept Number = std::movable<T> && requires(T& value, const T& copy, const U& other) {
    { value + other } -> std::convertible_to<T>;
    { value - other } -> std::convertible_to<T>;
    { value * other } -> std::convertible_to<T>;

    // requires 中的除法不求值，不会真的除以某个数；结果可转换也不意味着转换没有信息损失。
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

// const 序列必须能遍历；Num 要能与元素类型一起计算，而且 result += *position 必须有效。
// *position 可能返回代理对象，而不是元素引用；只检查 range_value_t 不足以证明这条累加语句能用。
template<typename Seq, typename Num>
concept Summable = std::ranges::input_range<const Seq> && std::movable<Num>
    && Arithmetic<Num, std::ranges::range_value_t<const Seq>>
    && requires(Num& result, std::ranges::iterator_t<const Seq>& position) {
        { result += *position } -> std::same_as<Num&>;
    };

// 从传入的 result 开始累加，返回 Num 结果；序列必须能安全遍历到终点，累加时还要避免溢出等所用数值类型不允许的情况。
template<typename Seq, typename Num> requires Summable<Seq, Num>
Num sum(const Seq& sequence, Num result)
{
    // 检查和执行都使用 ranges::begin/end；直接使用 *iterator 的结果，不假定它一定返回普通元素引用。
    auto iterator = std::ranges::begin(sequence);
    const auto sentinel = std::ranges::end(sequence);

    // 迭代器与哨兵只需可比较，终点类型不必与迭代器相同；不会解引用终点。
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
