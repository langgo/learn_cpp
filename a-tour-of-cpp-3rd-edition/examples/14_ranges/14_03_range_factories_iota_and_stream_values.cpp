/*
文件：examples/14_ranges/14_03_range_factories_iota_and_stream_values.cpp
示例：生成有限前缀与单遍流范围
作用：生成单值 7、整数 42 到 51，以及无界递增序列的前三项；再读取 1、2、3 这三个复数并输出平方。
知识点：
  - empty 产生空范围，single 自己保存一个值，都不需要外部容器。
  - 有上界的 iota 不包含上界；没有上界时要另设结束条件。
  - istream_view 每前进一步就读取新输入，不能重复读取同一份流数据。
  - transform 访问元素时才计算平方；整个过程中输入流都必须保持有效。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §14.3，原书第 188—188 页。
*/

#include <cassert>

import std;

int main()
{
    const auto empty = std::views::empty<int>;
    auto single = std::views::single(7);

    assert(empty.empty() && single.size() == 1 && *single.begin() == 7);

    std::cout << "single=" << *single.begin() << '\n';
    std::cout << "bounded:";

    // 遇到上界 52 前就结束，所以只输出 42 到 51。
    for (int value : std::views::iota(42, 52)) std::cout << ' ' << value;

    std::cout << '\n';
    std::cout << "unbounded taken:";

    // 用 take(3) 只取三项；不会让这个 int 序列一直递增到溢出。
    for (int value : std::views::iota(42) | std::views::take(3)) std::cout << ' ' << value;

    std::cout << '\n';

    std::istringstream input{"1 2 3"};

    // 视图从 input 读取，input 必须保持有效；每前进一步读取一个新值，不能回头重读同一份输入。
    auto complex_values = std::views::istream<std::complex<double>>(input);

    static_assert(std::ranges::input_range<decltype(complex_values)>);
    static_assert(!std::ranges::forward_range<decltype(complex_values)>);

    for (auto value : complex_values | std::views::transform([](auto number) { return number * number; }))
        std::cout << value << '\n';

    assert(input.eof());
}
