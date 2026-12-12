// 对应《A Tour of C++》第三版 §8.2.4，书第 107 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：定义概念。
import std;

template<typename T>
concept Boolean = requires(const T& result) {
    // 条件运算符执行上下文布尔转换；这里仅检查，不实际执行。
    { result ? true : false } -> std::same_as<bool>;
};

template<typename T, typename U = T>
concept EqualityComparable = requires(const T& first, const U& second) {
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

template<typename T, typename U = T>
concept Arithmetic = Number<T, U> && Number<U, T>;

template<typename S>
concept Sequence = std::ranges::input_range<S> && requires(S& sequence) {
    typename std::ranges::range_value_t<S>;
    typename std::ranges::iterator_t<S>;
    { std::ranges::begin(sequence) } -> std::same_as<std::ranges::iterator_t<S>>;
    { std::ranges::end(sequence) } -> std::same_as<std::ranges::sentinel_t<S>>;
    requires std::input_iterator<std::ranges::iterator_t<S>>;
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
    auto sequence = std::ranges::subrange(values, std::unreachable_sentinel);
    static_assert(Sequence<decltype(sequence)>);
    // 哨兵类型不同也能满足范围概念；此范围没有可达终点，因此不遍历。
    std::cout << "equality: int=true Plain=false\n";
    std::cout << "arithmetic=true array=true distinct sentinel=true\n";
}
