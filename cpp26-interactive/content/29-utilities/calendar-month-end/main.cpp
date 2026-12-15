#include <chrono>
#include <iostream>

int main() {
    using namespace std::chrono;
    // month_day_last 让标准库按具体年份计算二月末日。
    year_month_day_last common{year{2023}, month_day_last{February}};
    year_month_day_last leap{year{2024}, month_day_last{February}};
    std::cout << unsigned(year_month_day{common}.day()) << ' '
              << unsigned(year_month_day{leap}.day()) << '\n';
    year_month_day next{sys_days{year{2024} / February / day{29}} + days{1}};
    std::cout << int(next.year()) << ' ' << unsigned(next.month()) << ' '
              << unsigned(next.day()) << '\n';
}
