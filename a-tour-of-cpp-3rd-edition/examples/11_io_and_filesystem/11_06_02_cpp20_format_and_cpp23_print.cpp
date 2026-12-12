// 对应《A Tour of C++》第三版 §11.6.2；原书第 144—146 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++23；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    const auto greeting = std::format("Hello, {}", "World");
    assert(greeting == "Hello, World");
    std::cout << greeting << '\n';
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
    // %A 和 %B 的名称采用格式化所用 locale；这里是默认经典 locale。
    std::cout << std::format("ymd: {3:%A}, {2:%B} {1}, {0}\n", date.year(), date.day(), date.month(), std::chrono::weekday{date});
#if defined(CPP_TOUR_ENABLE_TIME_ZONES)
    // 格式化时区时间依赖标准库时区设施与数据库；本次没有执行。
    std::cout << std::format("zt: {}\n", std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::system_clock::now()});
#endif
    int value = 2;
    std::string runtime_format{"{}"};
    std::cout << "runtime: " << std::vformat(runtime_format, std::make_format_args(value)) << '\n';
    runtime_format = "{:%F}";
    try { (void)std::vformat(runtime_format, std::make_format_args(value)); }
    catch (const std::format_error&) { std::cout << "runtime mismatch: format_error\n"; }
    std::string buffer;
    std::format_to(std::back_inserter(buffer), "iterator: {} {}\n", "Hi!", 2022);
    std::cout << buffer;
    // C++23 print 使用标准格式设施；这里直接调用该接口，已实际运行。
    std::println("C++23 print: {}", 23);
}
