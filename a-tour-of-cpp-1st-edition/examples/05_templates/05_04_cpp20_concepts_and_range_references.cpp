// 对应《A Tour of C++》§5.4，原书第 62—64 页。
// 来源说明：现代补充：本程序最低 C++20；原书 C++11 的 concepts 是非形式设计要求。
// 学习重点：基于原书主题的 C++20 扩展，语言级约束与范围引用类型。
// 现代补充，最低标准：C++20。约束表达式合法性，语义仍由设计者保证。
#include <cassert>
#include <concepts>
#include <iostream>
#include <ranges>
#include <span>
#include <string>
#include <vector>

// 这是基于原书设计概念的 C++20 补充；input_range 检查 const 参数能否作为输入范围。
template<typename Container, typename Value>
concept Summable = std::ranges::input_range<const Container> && std::move_constructible<Value> &&
    // range_reference_t 查询解引用结果的类型；requires 只检查表达式，不在这里执行累加。
    requires(Value accumulator, std::ranges::range_reference_t<const Container> element) {
        accumulator += element;
    };

// 把可检查的要求放进接口，便于在约束不满足时拒绝候选；数学与值语义仍需类型自身保证。
template<typename Container, typename Value>
    requires Summable<Container, Value>
Value sum(const Container& container, Value value)
{
    // 与 input_range 约束使用相同的 ranges 查找，不混用范围 for 的 begin/end 查找规则。
    const auto finish = std::ranges::end(container);
    for (auto current = std::ranges::begin(container); current != finish; ++current) {
        // 保留解引用结果的引用类型；具名 element 与 requires 中的 element 都是左值表达式。
        auto&& element = *current;
        value += element;
    }
    // 返回具名参数需要可用的移动或复制构造；move_constructible 也允许由 const& 复制。
    return value;
}

// 特意要求 += 接收 int&，以检查函数体是否将视图元素的可写引用意外改成 const int&。
class Accumulator {
public:
    Accumulator& operator+=(int& value)
    {
        // 该实现仅读取所引用的整数，修改累加器自身；可写引用形参不意味着必须修改原元素。
        total_ += value;
        return *this;
    }
    int total() const { return total_; }
private:
    int total_ = 0;
};

// 该类型可在局部累加，但不能通过复制或移动构造返回；这里只检查约束是否拒绝这种返回类型。
class ImmobileAccumulator {
public:
    ImmobileAccumulator() = default;
    ImmobileAccumulator(const ImmobileAccumulator&) = delete;
    ImmobileAccumulator(ImmobileAccumulator&&) = delete;
    ImmobileAccumulator& operator+=(const int& value) { total_ += value; return *this; }
private:
    int total_ = 0;
};

int main()
{
    // std::regular 是 C++20 标准库概念；编译器检查相关操作，拷贝独立等语义仍是类型的契约。
    static_assert(std::regular<std::string>);
    static_assert(Summable<std::vector<int>, int>);
    // 用否定约束验证 int 不能累加 string，无需加入一个故意不能编译的 sum 调用。
    static_assert(!Summable<std::vector<std::string>, int>);
    static_assert(!Summable<std::vector<int>, ImmobileAccumulator>);
    const std::vector<int> numbers{1, 2, 3};
    const int result = sum(numbers, 0);
    assert(result == 6);
    std::cout << "constrained sum=" << result << '\n';
    std::cout << std::boolalpha << "string to int accepted="
              << Summable<std::vector<std::string>, int> << '\n';

    // const span 只限制视图对象，所指向的整数仍可通过 int& 访问。
    // const vector<int> 给出 const int&，而 const span<int> 仍给出 int&；视图的 const 不会传递到所指元素。
    static_assert(std::same_as<std::ranges::range_reference_t<const std::span<int>>, int&>);
    static_assert(Summable<std::span<int>, Accumulator>);
    int elements[]{1, 2, 3};
    // span 只借用元素，不拥有数组；本例数组存活到 main 结束，足以覆盖视图及求和的使用期。
    const std::span<int> view{elements};
    const auto accumulated = sum(view, Accumulator{});
    // 除了约束成立，还实例化并执行 sum，验证接受 int& 的累加器在函数体中确实可用。
    assert(accumulated.total() == 6);
    std::cout << "span reference sum=" << accumulated.total() << '\n';
    // iota 解引用产生纯右值；auto&& 延长临时值寿命，具名 element 可绑定到 int&。
    const auto generated = std::views::iota(1, 4);
    static_assert(Summable<decltype(generated), Accumulator>);
    const auto generated_sum = sum(generated, Accumulator{});
    assert(generated_sum.total() == 6);
}
