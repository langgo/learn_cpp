// 对应《A Tour of C++》第 3 版 §19.2.2（C++14 Language Features）；原书第 264 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。

#include <cassert>
import std;

template<class T> constexpr T kTwo = T{2};
constexpr int factorial(int value)
{
    int result = 1;
    for (int i = 2; i <= value; ++i) result *= i; // C++14 constexpr 允许循环。
    return result;
}
int main()
{
    auto owner = std::make_unique<int>(0b1010);
    // 初始化捕获可把不可复制的所有权对象移入闭包。
    auto read = [owned = std::move(owner)] { return *owned; };
    auto twice = [](auto value) { return value * kTwo<decltype(value)>; };
    static_assert(factorial(5) == 120, "constexpr loop");
    const int value = twice(read());
    assert(value == 20 && !owner);
    std::cout << "factorial=" << factorial(5) << " twice=" << value << '\n';
}
