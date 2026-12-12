// 对应《A Tour of C++》第 3 版 §16.2（Time）；书页 214。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
int main()
{
    using namespace std::chrono;
    const sys_days first{year{2024}/February/28};
    const auto second = first + days{2}; // 时间点加时长得到另一个时间点。
    const year_month_day date{second};
    assert(date == year{2024}/March/1);
    std::cout << std::format("date={:%F} elapsed={} days\n", date, (second - first).count());
    const auto elapsed = duration_cast<hours>(second - first);
    std::cout << "hours=" << elapsed.count() << '\n';
}
