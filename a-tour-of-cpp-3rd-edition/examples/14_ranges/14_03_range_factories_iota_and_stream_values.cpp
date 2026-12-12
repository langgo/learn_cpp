// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.3，原书第 188—188 页。
#include <cassert>
import std;

int main()
{
    const auto empty = std::views::empty<int>;
    auto single = std::views::single(7);
    assert(empty.empty() && single.size() == 1 && *single.begin() == 7);
    std::cout << "single=" << *single.begin() << '\n';
    std::cout << "bounded:";
    for (int value : std::views::iota(42, 52)) std::cout << ' ' << value;
    std::cout << '\n';
    std::cout << "unbounded taken:";
    // 先截断再遍历，不让有符号递增接近溢出。
    for (int value : std::views::iota(42) | std::views::take(3)) std::cout << ' ' << value;
    std::cout << '\n';
    std::istringstream input{"1 2 3"};
    auto complex_values = std::views::istream<std::complex<double>>(input);
    static_assert(std::ranges::input_range<decltype(complex_values)>);
    static_assert(!std::ranges::forward_range<decltype(complex_values)>);
    for (auto value : complex_values | std::views::transform([](auto number) { return number * number; }))
        std::cout << value << '\n';
    assert(input.eof());
}
