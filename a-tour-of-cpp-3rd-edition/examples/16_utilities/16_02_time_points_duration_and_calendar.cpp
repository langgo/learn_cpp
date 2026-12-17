/*
文件：examples/16_utilities/16_02_time_points_duration_and_calendar.cpp
示例：按天加减时刻，计算跨过闰日后的日期
作用：从 2024 年 2 月 28 日向后移动两天，验证结果为 3 月 1 日，并分别以天和小时显示这段间隔。
知识点：
  - 一个时刻加上两天得到另一个时刻；两个时刻相减得到相隔的时间。
  - sys_days 按天记录时刻，转换为 year_month_day 后能读出年、月、日。
  - duration_cast 可以把天数换成小时数，换算后的类型仍以小时为单位。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.2（Time）；书页 214。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

int main()
{
    using namespace std::chrono;

    // sys_days 按天记录时刻；2024 年有 2 月 29 日，加两天时会经过这一天。
    const sys_days first{year{2024}/February/28};
    const auto second = first + days{2}; // 时间点加时长得到另一个时间点。
    const year_month_day date{second};

    assert(date == year{2024}/March/1);

    std::cout << std::format("date={:%F} elapsed={} days\n", date, (second - first).count());

    // 两天可以完整换算成 48 小时；把较细单位换成较粗的整数单位时，零头可能被丢掉。
    const auto elapsed = duration_cast<hours>(second - first);

    std::cout << "hours=" << elapsed.count() << '\n';
}
