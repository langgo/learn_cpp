// 对应《A Tour of C++》§11.5.1（bind()）；原书第 126 页。
// 重点：绑定固定参数、占位符重排和重载选择，并与 lambda 调用比较。

#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>

// 只处理非负指数，且每步乘积须能由 int 表示。
int power(int base, int exponent)
{
    int result = 1;
    for (int index = 0; index < exponent; ++index) {
        result *= base;
    }
    return result;
}

double power(double base, double exponent)
{
    return std::pow(base, exponent);
}

int main()
{
    // 显式选择整数重载；全部绑定后可无参数调用。
    auto fixed = std::bind(static_cast<int (*)(int, int)>(&power), 3, 2);
    // 保存指数 2，底数在调用时由 _1 提供。
    auto square = std::bind(static_cast<int (*)(int, int)>(&power), std::placeholders::_1, 2);
    // _2、_1 重排参数，reverse(3,8) 计算 8-3。
    auto reverse = std::bind(std::minus<int>{}, std::placeholders::_2, std::placeholders::_1);
    // lambda 的参数类型使 power(value,2) 选中整数重载。
    auto lambda = [](int value) { return power(value, 2); };
    // 检查全部绑定、部分绑定及重排后的结果。
    assert(fixed() == 9 && square(4) == 16 && reverse(3, 8) == 5);
    // 结果相同不表示两种对象具有相同类型或存储。
    assert(lambda(4) == square(4));
    std::cout << "fixed=" << fixed() << '\n';
    std::cout << "square=" << square(4) << '\n';
    std::cout << "reordered=" << reverse(3, 8) << '\n';
    std::cout << "lambda=" << lambda(4) << '\n';
}
