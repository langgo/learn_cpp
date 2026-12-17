/*
文件：examples/15_pointers_and_value_containers/15_03_03_pair_search_results_and_equal_range.cpp
示例：用 pair 返回查找结果，再查出所有同名记录
作用：查找 Ada 并返回元素指针与错误码，再在有序记录中找出名称为 Reg 的两项区间。
知识点：
  - pair 同时返回元素地址和状态码；结构化绑定可以把两个结果分别取出来。
  - equal_range 返回 [first,last)，不包含 last；两个元素都不比对方小时，比较器把它们看作等价。
  - vector 换内存、删除元素或被销毁后，返回的地址和迭代器可能不能继续使用。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.3.3（pair）；书页 205。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

enum class ErrorCode { good, missing };

struct Entry { std::string name; int value; };

// 按 name 查找第一项：成功返回元素指针与 good，失败返回 nullptr 与 missing。
// 返回地址指向 entries 的原元素；元素被销毁、删除或地址失效后，就不能再用这个指针。
std::pair<Entry*, ErrorCode> search(std::vector<Entry>& entries, const std::string& name)
{
    auto found = std::find_if(entries.begin(), entries.end(),
                             [&](const Entry& entry) { return entry.name == name; });
    if (found == entries.end()) return {nullptr, ErrorCode::missing};
    return {&*found, ErrorCode::good};
}

int main()
{
    std::vector<Entry> entries{{"Ada", 1}, {"Reg", 2}, {"Reg", 3}};

    // 成功状态确认后才访问 pointer；查找失败的 pair 会包含 nullptr。
    auto [pointer, error] = search(entries, "Ada");

    assert(error == ErrorCode::good && pointer->value == 1);

    auto less = [](const Entry& left, const Entry& right) { return left.name < right.name; };

    // entries 初始化时已按 name 排好序；这里用按 name 比较的 less 查找，name 相同的记录在比较器下等价。
    auto [first, last] = std::equal_range(entries.begin(), entries.end(), Entry{"Reg", 0}, less);
    std::pair deduced{first, 2};
    auto made = std::make_pair(first, 2);

    assert(deduced == made && std::distance(first, last) == 2);

    std::cout << "found=" << pointer->name << ':' << pointer->value << " equal=";

    // 循环从 first 开始，到 last 之前结束；这里只比较 name，不比较 value。
    for (auto it = first; it != last; ++it) std::cout << it->value << ' ';
    std::cout << '\n';
}
