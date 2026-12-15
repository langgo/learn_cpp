/*
文件：examples/11_io_and_filesystem/11_06_01_sticky_precision_bases_and_chrono_output.cpp
示例：查看流格式设置会影响哪些后续输出
作用：输出整数进制、浮点格式和精度，再显示宽度、填充、日期、时长及其他标准类型。
知识点：
  - 进制和浮点格式设置会继续生效，切换时要明确设置新格式。
  - defaultfloat 的 precision 控制有效数字；fixed 和 scientific 控制小数点后位数。
  - setw 只影响下一个字段，填充字符与对齐方式会继续生效。
  - 日历和时长有标准输出接口；时区输出还需要库支持和时区数据库。
背景与标准：
  对应《A Tour of C++》第三版 §11.6.1；原书第 143—144 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    std::ostringstream output;

    // hex、oct 会影响后面的整数；最后用 dec 切回十进制。
    output << 1234 << ' ' << std::hex << 1234 << ' ' << std::oct << 1234 << ' ' << std::dec << 1234;

    assert(output.str() == "1234 4d2 2322 1234");

    std::cout << output.str() << '\n';

    constexpr double value = 123.456;

    std::cout << value << "; " << std::scientific << value << "; " << std::hexfloat << value
              << "; " << std::fixed << value << "; " << std::defaultfloat << value << '\n';

    // 已切回 defaultfloat，precision 控制有效数字位数；整数 123456 不受它影响。
    std::cout.precision(8);
    std::cout << "precision(8): " << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    std::cout.precision(4);
    std::cout << "precision(4): " << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    std::cout << "sticky: " << 1234.56789 << '\n';

    // setw 的宽度只用于下一个字段；填充字符和对齐方式会继续用于后面的输出。
    std::cout << std::setfill('_') << std::setw(6) << std::right << 42 << ' ' << 42 << '\n';
    std::cout << std::setfill(' ') << std::left << std::setw(6) << 42 << '|' << std::right << '\n';

    using namespace std::chrono_literals;

    // 组合年月日不代表日期一定有效，先用 ok() 检查 2021 年 11 月 28 日是否合法。
    const auto birthday = std::chrono::November / 28 / 2021;

    assert(birthday.ok());

    std::cout << "birthday: " << birthday << "; duration: " << 500ms << '\n';
#if defined(CPP_TOUR_ENABLE_TIME_ZONES)
    // 只有库支持时区并且能找到时区数据库，才能开启这个分支；本次未执行。
    std::cout << "zt: " << std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()} << '\n';
#endif

    std::cout << "complex: " << std::complex<double>{2, 3} << "; bits: " << std::bitset<4>{5} << '\n';
}
