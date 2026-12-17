/*
文件：examples/19_history_and_compatibility/19_01_01_language_timeline_and_constexpr_lookup.cpp
示例：按年份查询固定的 C++ 历史记录
作用：保存 1979 至 2020 年的语言名称，查询 C++11、C++20 条目，再打印各年份和名称。
知识点：
  - constexpr 让这份固定数据可以在编译时查询。
  - C++17 可从元素推导 array 的类型和大小，省去模板实参。
  - string_view 直接指向具有静态存储期的字符串字面量，不再分配文本。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.1.1（Timeline）；原书第 256 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。
*/

#include <cassert>

import std;

struct Milestone { int year; std::string_view name; };

constexpr std::array milestones{
    Milestone{1979, "C with Classes"}, Milestone{1984, "C++"},
    Milestone{1998, "C++98"}, Milestone{2011, "C++11"},
    Milestone{2014, "C++14"}, Milestone{2017, "C++17"}, Milestone{2020, "C++20"}
};

// 在表中查找年份，返回对应的名称文本（指向表中的字符串字面量）；查不到返回 not listed，不能据此判断编译器支持情况。
constexpr std::string_view standard_in(int year)
{
    for (const auto& milestone : milestones)
        if (milestone.year == year) return milestone.name;

    return "not listed";
}

int main()
{
    // 可以在编译时查询这份时间表；它记录历史，不说明当前编译器实现了哪些功能。
    static_assert(standard_in(2020) == "C++20");
    assert(standard_in(2011) == "C++11");

    for (const auto& milestone : milestones)
        std::cout << milestone.year << ' ' << milestone.name << '\n';
}
