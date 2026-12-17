/*
文件：examples/11_io_and_filesystem/11_06_02_cpp20_format_and_cpp23_print.cpp
示例：为每个输出字段分别指定格式
作用：输出不同编号、进制、浮点和日期格式，检查运行期格式错误，并演示追加字符和直接打印。
知识点：
  - format 中的说明符只控制当前字段，不改变流以后的格式设置。
  - 可以重复或调整参数编号，但同一格式串不能混用自动和手动编号。
  - vformat 读取运行期格式串；格式与参数类型不匹配时抛出 format_error。
  - format 从 C++20 提供，print 和 println 从 C++23 提供；时区格式仍需要相关支持。
背景与标准：
  对应《A Tour of C++》第三版 §11.6.2；原书第 144—146 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。
*/

#include <cassert>

import std;

int main()
{
    const auto greeting = std::format("Hello, {}", "World");

    assert(greeting == "Hello, World");

    std::cout << greeting << '\n';

    // 每个字段都读取第 0 个参数 1234，但各自选择不同进制。
    std::cout << std::format("{0} {0:x} {0:o} {0:d} {0:b}\n", 1234);
    std::cout << std::format("{3} {1:x} {2:o} {0:b}\n", 0, 111, 222, 333);
    std::cout << std::format("{0}; {0:e}; {0:a}; {0:f}; {0:g}\n", 123.456);
    std::cout << std::format("precision(8): {:.8} {} {}\n", 1234.56789, 1234.56789, 123456);
    std::cout << std::format("precision(4): {:.4} {} {}\n", 1234.56789, 1234.56789, 123456);
    std::cout << std::format("next: {}\n", 1234.56789);
    std::cout << std::format("alignment: |{:*>6}| |{:_<6}|\n", 42, 42);

    using namespace std::chrono_literals;
    const auto date = 2021y / std::chrono::March / 30;

    std::cout << std::format("birthday: {}\n", std::chrono::November / 28 / 2021);

    // 星期和月份名称由 locale 决定；这里用默认经典 locale，所以得到英文名称。
    std::cout << std::format("ymd: {3:%A}, {2:%B} {1}, {0}\n", date.year(), date.day(), date.month(), std::chrono::weekday{date});
#if defined(CPP_TOUR_ENABLE_TIME_ZONES)
    // 输出带时区的时间还需要标准库支持和时区数据库；本次没有执行。
    std::cout << std::format("zt: {}\n", std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()});
#endif

    // 接口要求传入左值，所以先把 2 放进 value；本例的 int 会按值保存。
    int value = 2;

    std::string runtime_format{"{}"};

    std::cout << "runtime: " << std::vformat(runtime_format, std::make_format_args(value)) << '\n';

    // %F 要求日期，传入的却是 int；vformat 在运行时检查到不匹配并抛出 format_error。
    runtime_format = "{:%F}";
    try { (void)std::vformat(runtime_format, std::make_format_args(value)); }
    catch (const std::format_error&) { std::cout << "runtime mismatch: format_error\n"; }
    std::string buffer;

    // back_inserter 把字符逐个追加到 buffer，string 会按需要增长。
    std::format_to(std::back_inserter(buffer), "iterator: {} {}\n", "Hi!", 2022);

    std::cout << buffer;

    // println 用标准格式字符串直接输出并换行；这是 C++23 接口，已实际运行。
    std::println("C++23 print: {}", 23);
}
