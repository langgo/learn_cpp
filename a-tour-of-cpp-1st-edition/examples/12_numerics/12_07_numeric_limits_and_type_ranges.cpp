// 对应《A Tour of C++》§12.7（Numeric Limits）；原书第 138 页。
// 重点：用类型性质检查数值适用范围，区分浮点 min 与 lowest。

#include <cassert>
#include <iostream>
#include <limits>

int main()
{
    // 检查标准保证的最小范围，不假定 int 32 位或 char 有符号。
    static_assert(std::numeric_limits<int>::max() >= 32767, "required int range");
    // is_integer 查询类型，不查询对象值。
    static_assert(std::numeric_limits<unsigned int>::is_integer, "integer type required");
    // max 是 constexpr，可在编译期检查所需输入范围。
    constexpr int required_maximum = 10000;
    static_assert(std::numeric_limits<int>::max() >= required_maximum, "input does not fit");
    // 浮点 min 是最小正正规值；非正规值另看 denorm_min。
    const bool normal_positive = std::numeric_limits<double>::min() > 0.0;
    // lowest 是最低有限值，与正值 min 不同。
    const bool lowest_negative = std::numeric_limits<double>::lowest() < 0.0;
    // 只检查符号性质；输入能装下不保证中间运算不溢出。
    assert(normal_positive && lowest_negative);
    std::cout << std::boolalpha;
    std::cout << "int supports 10000=" << (std::numeric_limits<int>::max() >= required_maximum) << '\n';
    std::cout << "double min positive=" << normal_positive << '\n';
    std::cout << "double lowest negative=" << lowest_negative << '\n';
}
