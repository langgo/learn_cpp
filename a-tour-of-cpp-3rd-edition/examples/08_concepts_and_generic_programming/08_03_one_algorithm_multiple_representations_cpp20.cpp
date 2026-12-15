/*
文件：examples/08_concepts_and_generic_programming/08_03_one_algorithm_multiple_representations_cpp20.cpp
示例：同一受约束算法处理不同序列表示
作用：用 total 分别累加 vector 和 list 中相同的整数值，验证表示变化不影响结果。
知识点：
  - IntegerRange 检查只读范围能否逐项读取整数，并把 *position 加进 long long。
  - 算法使用迭代器与哨兵接口，不依赖连续存储或随机访问。
  - 改用 long long 能保存更大的常见整数总和，但仍不能超出它的数值范围。
背景与标准：
  对应《A Tour of C++》第三版 §8.3，书第 112 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：泛型编程。
*/

#include <cassert>

import std;

// 直接检查 total += *position；若 *position 返回代理临时值，不能先给它取名字变成左值，再用那个表达式代替检查。
template<typename R>
concept IntegerRange = std::ranges::input_range<const R>
    && std::integral<std::ranges::range_value_t<const R>>
    && requires(long long& total, std::ranges::iterator_t<const R>& position) {
        { total += *position } -> std::same_as<long long&>;
    };

// 从 0 开始逐项累加并返回 long long；范围必须能完整遍历，每一步总和都不能超出 long long 的范围。
long long total(const IntegerRange auto& values)
{
    long long result = 0;
    auto position = std::ranges::begin(values);
    const auto sentinel = std::ranges::end(values);

    // 检查和执行都使用 ranges::begin/end；直接使用 *position，不假定它返回普通元素引用。
    for (; position != sentinel; ++position) result += *position;
    return result;
}

int main()
{
    const std::vector<int> vector{1, 2, 3};

    // list 的元素不连续，算法仅前进和解引用，因而无需改写来适配这种存储。
    const std::list<int> list{1, 2, 3};
    const auto first = total(vector);
    const auto second = total(list);

    assert(first == 6 && second == first);

    std::cout << "vector=" << first << " list=" << second << '\n';
}
