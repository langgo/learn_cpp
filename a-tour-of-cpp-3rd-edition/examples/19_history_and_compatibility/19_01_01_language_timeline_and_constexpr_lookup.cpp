// 对应《A Tour of C++》第 3 版 §19.1.1（Timeline）；原书第 256 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

struct Milestone { int year; std::string_view name; };
constexpr std::array milestones{
    Milestone{1979, "C with Classes"}, Milestone{1984, "C++"},
    Milestone{1998, "C++98"}, Milestone{2011, "C++11"},
    Milestone{2014, "C++14"}, Milestone{2017, "C++17"}, Milestone{2020, "C++20"}
};
constexpr std::string_view standard_in(int year)
{
    for (const auto& milestone : milestones)
        if (milestone.year == year) return milestone.name;
    return "not listed";
}
int main()
{
    // 时间线数据可在编译期查询；它描述历史，不能表示当前实现支持度。
    static_assert(standard_in(2020) == "C++20");
    assert(standard_in(2011) == "C++11");
    for (const auto& milestone : milestones)
        std::cout << milestone.year << ' ' << milestone.name << '\n';
}
