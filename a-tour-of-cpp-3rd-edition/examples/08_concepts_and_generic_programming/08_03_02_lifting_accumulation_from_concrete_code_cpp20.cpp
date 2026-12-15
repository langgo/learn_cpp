/*
文件：examples/08_concepts_and_generic_programming/08_03_02_lifting_accumulation_from_concrete_code_cpp20.cpp
示例：从具体累加提炼迭代器与范围模板
作用：对比固定 vector 累加、迭代器区间和只读范围接口，并保留调用者提供的累加初值。
知识点：
  - 把固定的 vector<int> 和 double 改成参数后，同一累加循环就能用于其他序列和初值。
  - Accumulation 一起检查迭代器和数值类型，并确认 result += *position 返回 Val&。
  - 范围接口使用各自的迭代器与哨兵，避免假定终点类型相同。
背景与标准：
  对应《A Tour of C++》第三版 §8.3.2，书第 112 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：用模板抽象。
*/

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

// first 和 last 必须来自同一段有效区间，类型相同；读取 first 到 last 之前，从 result 开始累加并返回 Val。
// 每次加法和转回 Val 都要满足对应类型的数值规则，例如有符号整数不能溢出。
// 概念检查类型和表达式，不检查实际传入的数值。
template<typename Iter, typename Val> requires Accumulation<Iter, Val>
Val accumulate_values(Iter first, Iter last, Val result)
{
    for (; first != last; ++first) result += *first;
    return result;
}

// 读取 const 范围，所以检查的也是 const R；范围必须能安全遍历到终点，初值和数值限制与上面的版本相同。
template<typename R, typename Val>
    requires std::ranges::forward_range<const R>
        && Accumulation<std::ranges::iterator_t<const R>, Val>
Val accumulate_values(const R& values, Val result)
{
    auto position = std::ranges::begin(values);
    const auto sentinel = std::ranges::end(values);

    // 实际遍历和约束检查都使用 ranges::begin/end；直接累加 *position，不先把代理临时值改成另一个左值。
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

    // 由 double 初值决定 Val 的类型和起点，容器换成 list 不改变累加表达式的任务。
    const auto continued = accumulate_values(list, concrete);

    assert(iterator_result == 6 && range_result == 16);

    // 浮点输出核对本次结果，不用精确相等断言。
    std::cout << "concrete=" << concrete << " iterator=" << iterator_result << '\n';
    std::cout << "range with initial=" << range_result << " continued=" << continued << '\n';
}
