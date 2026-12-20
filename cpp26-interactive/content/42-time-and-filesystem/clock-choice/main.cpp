#include <chrono>
#include <iostream>
#include <type_traits>

int main() {
    using namespace std::chrono;
    // 持续时间使用稳定时钟，日历时间点使用系统时钟类型。
    steady_clock::time_point start{};
    auto deadline = start + milliseconds{250};
    sys_seconds epoch{seconds{0}};
    auto next_day = epoch + hours{24};
    std::cout << duration_cast<milliseconds>(deadline - start).count() << '\n';
    std::cout << duration_cast<hours>(next_day - epoch).count() << '\n';
    std::cout << std::boolalpha << steady_clock::is_steady << ' '
              << std::is_same<steady_clock, system_clock>::value << '\n';
}
