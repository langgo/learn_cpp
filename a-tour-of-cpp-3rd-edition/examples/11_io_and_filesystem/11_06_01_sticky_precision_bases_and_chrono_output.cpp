// 对应《A Tour of C++》第三版 §11.6.1；原书第 143—144 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::ostringstream output;
    // 进制和浮点格式会持续影响后续同类值；显式恢复十进制。
    output << 1234 << ' ' << std::hex << 1234 << ' ' << std::oct << 1234 << ' ' << std::dec << 1234;
    assert(output.str() == "1234 4d2 2322 1234");
    std::cout << output.str() << '\n';
    constexpr double value = 123.456;
    std::cout << value << "; " << std::scientific << value << "; " << std::hexfloat << value
              << "; " << std::fixed << value << "; " << std::defaultfloat << value << '\n';
    std::cout.precision(8);
    std::cout << "precision(8): " << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    std::cout.precision(4);
    std::cout << "precision(4): " << 1234.56789 << ' ' << 1234.56789 << ' ' << 123456 << '\n';
    std::cout << "sticky: " << 1234.56789 << '\n';
    // setw 只影响下一个字段，填充与对齐状态则持续保留。
    std::cout << std::setfill('_') << std::setw(6) << std::right << 42 << ' ' << 42 << '\n';
    std::cout << std::setfill(' ') << std::left << std::setw(6) << 42 << '|' << std::right << '\n';
    using namespace std::chrono_literals;
    const auto birthday = std::chrono::November / 28 / 2021;
    assert(birthday.ok());
    std::cout << "birthday: " << birthday << "; duration: " << 500ms << '\n';
#if defined(CPP_TOUR_ENABLE_TIME_ZONES)
    // 标准库支持时区且数据库可用时，才能显式开启此分支；本次未执行。
    std::cout << "zt: " << std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()} << '\n';
#endif
    std::cout << "complex: " << std::complex<double>{2, 3} << "; bits: " << std::bitset<4>{5} << '\n';
}
