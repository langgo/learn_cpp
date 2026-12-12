// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §14.6，原书第 194—194 页。
#include <cassert>
import std;

int main()
{
    auto finite = std::views::iota(1) | std::views::filter([](int value) { return value % 2 != 0; })
                                    | std::views::take(3);
    static_assert(std::ranges::view<decltype(finite)>);
    static_assert(std::ranges::input_range<decltype(finite)>);
    // 无限工厂先取有限前缀，再交给算法完整遍历。
    int sum = 0;
    std::ranges::for_each(finite, [&sum](int value) {
        sum += value;
        std::cout << value << '\n';
    });
    assert(sum == 9);
    std::cout << "sum=" << sum << '\n';
}
