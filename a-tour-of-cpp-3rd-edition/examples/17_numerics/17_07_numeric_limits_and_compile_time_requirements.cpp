/*
文件：examples/17_numerics/17_07_numeric_limits_and_compile_time_requirements.cpp
示例：查询数值类型的范围和精度，并在编译时检查范围
作用：查询 char 符号性、整数范围及字节大小，验证程序所需的小整数范围，并区分浮点 min、lowest 和 epsilon。
知识点：
  - numeric_limits 可以查类型能保存多大的数，以及实际精度；部分结果由实现决定。
  - static_assert 检查本程序需要的范围，不能证明所有机器都满足更大的范围要求。
  - 浮点 min 返回最小正正规数，lowest 返回最小有限数；epsilon 只说明 1 与下一个可保存值的差。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §17.7；书页 234。
  重点：查询类型的范围和精度，检查环境条件；用 sizeof 查询字节数。
*/

#include <cassert>
#include <climits>

import std;

int main()
{
    // 原书要求有符号 char 和较大 int；先查询，不把实现选择当成保证。
    constexpr bool signed_char = std::numeric_limits<char>::is_signed;
    constexpr bool large_int = std::numeric_limits<int>::max() > 100000;

    static_assert(std::numeric_limits<int>::max() >= 32767, "required int range");

    // max() 可以在编译时求值，因此能用 static_assert 检查 int 的最大值是否满足程序要求。
    static_assert(std::numeric_limits<int>::max() >= 10000, "input range required");

    // 浮点 min() 查询最小的正正规数；要查询最小有限值，用 lowest()。
    const bool normal_positive = std::numeric_limits<double>::min() > 0.0;
    const bool lowest_negative = std::numeric_limits<double>::lowest() < 0.0;

    assert(normal_positive && lowest_negative);

    std::cout << std::boolalpha << "implementation char signed=" << signed_char
              << " int above 100000=" << large_int << '\n';

    // sizeof(int) 返回字节数，CHAR_BIT 给出每字节位数；不能直接把字节数当作位宽。
    std::cout << "implementation int bytes=" << sizeof(int) << " bits per byte=" << CHAR_BIT << '\n';
    std::cout << "double min positive=" << normal_positive
              << " lowest negative=" << lowest_negative << '\n';

    // epsilon 只描述 1 附近的间隔，不是所有运算的误差上界。
    std::cout << std::scientific << std::setprecision(6)
              << "implementation double digits=" << std::numeric_limits<double>::digits
              << " max exponent=" << std::numeric_limits<double>::max_exponent
              << " epsilon=" << std::numeric_limits<double>::epsilon() << '\n';
}
