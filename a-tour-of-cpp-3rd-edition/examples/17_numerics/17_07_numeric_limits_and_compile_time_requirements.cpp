// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.7；书页 234。
// 重点：类型性质和环境要求；字节数需用 sizeof 而非 numeric_limits。
#include <cassert>
#include <climits>
import std;

int main()
{
    // 原书要求有符号 char 和较大 int；先查询，不把实现选择当成保证。
    constexpr bool signed_char = std::numeric_limits<char>::is_signed;
    constexpr bool large_int = std::numeric_limits<int>::max() > 100000;
    static_assert(std::numeric_limits<int>::max() >= 32767, "required int range");
    // max 是 constexpr，可把程序的确切范围要求变成编译期检查。
    static_assert(std::numeric_limits<int>::max() >= 10000, "input range required");
    const bool normal_positive = std::numeric_limits<double>::min() > 0.0;
    const bool lowest_negative = std::numeric_limits<double>::lowest() < 0.0;
    assert(normal_positive && lowest_negative);
    std::cout << std::boolalpha << "implementation char signed=" << signed_char
              << " int above 100000=" << large_int << '\n';
    std::cout << "implementation int bytes=" << sizeof(int) << " bits per byte=" << CHAR_BIT << '\n';
    std::cout << "double min positive=" << normal_positive
              << " lowest negative=" << lowest_negative << '\n';
    // epsilon 只描述 1 附近的间隔，不是所有运算的误差上界。
    std::cout << std::scientific << std::setprecision(6)
              << "implementation double digits=" << std::numeric_limits<double>::digits
              << " max exponent=" << std::numeric_limits<double>::max_exponent
              << " epsilon=" << std::numeric_limits<double>::epsilon() << '\n';
}
