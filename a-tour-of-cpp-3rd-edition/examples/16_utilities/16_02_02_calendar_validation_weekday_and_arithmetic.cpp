/*
文件：examples/16_utilities/16_02_02_calendar_validation_weekday_and_arithmetic.cpp
示例：检查日期和星期，再计算七天后的日期
作用：核对 2018 年 4 月 7 日为星期六，识别零日号，计算 2022 年 2 月 25 日后七天，并检查闰日。
知识点：
  - year_month_day 保存年、月、日，创建对象时不会自动拒绝不存在的日期。
  - 用 ok() 检查日期是否存在，再转成 sys_days 按天加减。
  - 查询星期和部分日期计算可以在编译时完成，并用 static_assert 检查。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.2.2（Calendars）；书页 214。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

int main()
{
    using namespace std::chrono;
    using namespace std::chrono_literals;
    const auto spring_day = April/7/2018;
    constexpr auto equivalent = 2018y/April/7;

    static_assert(weekday{sys_days{equivalent}} == Saturday);

    std::cout << std::format("{:%F} {:%A}\n", spring_day, weekday{sys_days{spring_day}});

    // 对象可以保存 0 号这类无效日期；这里只检查 ok()，不把它当作正常日期来计算。
    const auto invalid = January/0/2024;

    assert(!invalid.ok()); // 构造本身不拒绝无效日期；日期计算的结果也需要检查。

    std::cout << "January/0 valid=" << invalid.ok() << '\n';

    auto point = sys_days{February/25/2022};
    point += days{7}; // 转为日精度时间点后，可以跨月计算。

    // 先加七天，再读出年、月、日，结果就会正确落在下一个月。
    const year_month_day result{point};

    assert(result == year{2022}/March/4);

    std::cout << std::format("{:%F} {:%B}/{:%d}/{:%Y}\n", result, result, result, result);

    const auto leap_day = February/29/2024;

    assert(leap_day.ok());

    std::cout << "leap day valid=" << leap_day.ok() << '\n';
}
