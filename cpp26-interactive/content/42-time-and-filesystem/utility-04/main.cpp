#include <iostream>
#include <chrono>

int main() {
    using namespace std::chrono;
    year_month_day invalid{year{2024}, month{2}, day{30}};
    year_month_day leap{year{2024}, month{2}, day{29}};
    std::cout << std::boolalpha << invalid.ok() << " " << leap.ok() << "\n";
    // 只转换已验证的日期；sys_days 是按天精度的 system_clock 时间点。
    if (leap.ok()) {
        year_month_day next{sys_days{leap} + days{1}};
        std::cout << int(next.year()) << " " << unsigned(next.month()) << " "
                  << unsigned(next.day()) << "\n";
    }
}
