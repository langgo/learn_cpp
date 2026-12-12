// 对应《A Tour of C++》第 3 版 §19.2.4（C++20 Language Features）；原书第 265 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

struct Point {
    int x;
    int y;
    auto operator<=>(const Point&) const = default; // 成员顺序决定默认比较顺序。
};
template<std::integral T>
constexpr T twice(T value) { return value * 2; }
consteval int extent() { return 4; }
constinit int count = extent(); // 保证静态初始化，不表示运行时不可修改。
int main()
{
    Point first{.x = 1, .y = 2};
    Point second{.x = 1, .y = 3};
    const int result = twice(count);
    assert(first < second && result == 8);
    std::cout << "ordered=" << std::boolalpha << (first < second) << " twice=" << result << '\n';
}
