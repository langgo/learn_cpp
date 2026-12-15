/*
文件：examples/08_concepts_and_generic_programming/08_02_04_equality_arithmetic_and_sequence_concepts_cpp20.cpp
示例：布尔转换、双类型运算与序列关联要求
作用：用静态断言比较自定义概念的接受范围，并构造不同哨兵类型的范围而不遍历。
知识点：
  - 条件表达式能使用显式 operator bool，不等于普通隐式转换也接受它。
  - 可以同时检查两种类型，例如 T 与 U 能否比较、交换左右方向后还能否计算。
  - 类型要求检查名称是否是类型；嵌套要求再检查元素类型和迭代器值类型是否相同。
  - 类型满足范围概念并不保证当前范围存在可达终点。
背景与标准：
  对应《A Tour of C++》第三版 §8.2.4，书第 107 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：定义概念。
*/

import std;

template<typename T>
concept Boolean = requires(const T& result) {
    // 检查 result 能不能作为条件判断，这叫上下文布尔转换；不会真的调用转换函数。
    { result ? true : false } -> std::same_as<bool>;
};

template<typename T, typename U = T>
concept EqualityComparable = requires(const T& first, const U& second) {
    // Boolean 约束作用于相等表达式的结果类型，而不是 first 或 second 的类型。
    { first == second } -> Boolean;
    { first != second } -> Boolean;
    { second == first } -> Boolean;
    { second != first } -> Boolean;
};

template<typename T, typename U = T>
concept Number = std::movable<T> && requires(T& first, const T& copy, const U& second) {
    { first + second } -> std::convertible_to<T>;
    { first - second } -> std::convertible_to<T>;
    { first * second } -> std::convertible_to<T>;
    { first / second } -> std::convertible_to<T>;
    { first += second } -> std::same_as<T&>;
    { first -= second } -> std::same_as<T&>;
    { first *= second } -> std::same_as<T&>;
    { first /= second } -> std::same_as<T&>;
    { first = copy } -> std::same_as<T&>;
    { first = 0 } -> std::same_as<T&>;
};

// 同时检查 T 与 U、U 与 T 两个方向能否计算；检查通过也不保证数值转换不会丢失精度。
template<typename T, typename U = T>
concept Arithmetic = Number<T, U> && Number<U, T>;

template<typename S>
concept Sequence = std::ranges::input_range<S> && requires(S& sequence) {
    typename std::ranges::range_value_t<S>;
    typename std::ranges::iterator_t<S>;
    { std::ranges::begin(sequence) } -> std::same_as<std::ranges::iterator_t<S>>;
    { std::ranges::end(sequence) } -> std::same_as<std::ranges::sentinel_t<S>>;
    requires std::input_iterator<std::ranges::iterator_t<S>>;

    // 这条 requires 要求两个类型相同；前面的 typename 只检查类型名是否存在。
    requires std::same_as<std::ranges::range_value_t<S>,
                          std::iter_value_t<std::ranges::iterator_t<S>>>;
};

struct Plain { int value; };

struct ExplicitBool { explicit operator bool() const { return true; } };

int main()
{
    static_assert(Boolean<ExplicitBool>);
    static_assert(EqualityComparable<int> && EqualityComparable<int, double>);
    static_assert(!EqualityComparable<Plain> && !EqualityComparable<int, std::string>);
    static_assert(Arithmetic<int, double> && !Number<std::string>);
    static_assert(Sequence<int[3]> && Sequence<std::vector<int>>);

    int values[]{1, 2, 3};

    // 不可达哨兵永远不等于迭代器，若继续遍历会越过数组；本例只验证类型能力。
    auto sequence = std::ranges::subrange(values, std::unreachable_sentinel);

    static_assert(Sequence<decltype(sequence)>);

    // 哨兵类型不同也能满足范围概念；此范围没有可达终点，因此不遍历。
    std::cout << "equality: int=true Plain=false\n";
    std::cout << "arithmetic=true array=true distinct sentinel=true\n";
}
