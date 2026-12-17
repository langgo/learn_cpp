/*
文件：examples/14_ranges/14_05_03_range_categories_views_and_overload_selection.cpp
示例：按范围能力选择求和重载
作用：对 1、2、3 求和时，vector 选择下标版本，list 选择逐项版本；筛出 vector 的奇数后再求和，得到 4。
知识点：
  - 范围概念检查整段数据能怎么访问，例如只能逐项读，还是能直接跳到某项。
  - vector 同时满足两个重载要求，编译器选择要求更强的随机访问版本。
  - filter 找下一项可能要扫描多个源元素，因此不支持随机下标，也不能直接查询大小。
  - 是 view 不代表能随机访问，也不代表能直接取得元素数。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §14.5.3，原书第 193—194 页。
*/

#include <cassert>

import std;

// 从头到尾加一遍。元素要能加进 long，遍历必须能结束，每一步结果都不能超出 long 的范围。
// 如果传入输入流范围，读过的数据会被消耗，不能期待再次得到同一批值。
template<std::ranges::input_range R>
long sum_range(R&& range)
{
    std::cout << "input path\n";

    long sum = 0;
    for (auto value : range) sum += value;
    return sum;
}

// 通过下标逐项求和。元素要能加进 long，每一步结果都不能超出 long 的范围。
// range 使用的数据必须还在，遍历必须能结束；函数返回总和，不保存访问位置。
template<std::ranges::random_access_range R>
long sum_range(R&& range)
{
    std::cout << "random access path\n";

    long sum = 0;
    auto position = std::ranges::begin(range);
    const auto count = std::ranges::distance(range);
    for (std::ranges::range_difference_t<R> index = 0; index < count; ++index) sum += position[index];
    return sum;
}

int main()
{
    std::vector<int> vector{1, 2, 3};
    std::list<int> list{1, 2, 3};

    static_assert(std::ranges::contiguous_range<decltype(vector)>);
    static_assert(std::ranges::common_range<decltype(list)>);
    static_assert(std::ranges::output_range<decltype(vector), int>);

    // vector 既能逐项读又能直接跳到指定位置，所以编译器选择要求更强的随机访问版本。
    const auto first = sum_range(vector);
    const auto second = sum_range(list);

    assert(first == 6 && second == 6);

    // 要找筛选后的第 n 项，可能先跳过好几个源元素；不能因为原数据是 vector 就对这个视图直接用下标。
    auto odd = vector | std::views::filter([](int value) { return value % 2 != 0; });

    static_assert(std::ranges::view<decltype(odd)>);
    static_assert(!std::ranges::random_access_range<decltype(odd)>);
    static_assert(!std::ranges::sized_range<decltype(odd)>);

    const auto selected = sum_range(odd);

    assert(selected == 4);

    std::cout << "sums=" << first << ' ' << second << ' ' << selected << '\n';
}
