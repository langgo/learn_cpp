// 对应《A Tour of C++》第 3 版 §15.3.3（pair）；书页 205。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
enum class ErrorCode { good, missing };
struct Entry { std::string name; int value; };
std::pair<Entry*, ErrorCode> search(std::vector<Entry>& entries, const std::string& name)
{
    auto found = std::find_if(entries.begin(), entries.end(),
                             [&](const Entry& entry) { return entry.name == name; });
    if (found == entries.end()) return {nullptr, ErrorCode::missing};
    return {&*found, ErrorCode::good}; // 指针借用 vector 元素，不能跨越失效操作。
}
int main()
{
    std::vector<Entry> entries{{"Ada", 1}, {"Reg", 2}, {"Reg", 3}};
    auto [pointer, error] = search(entries, "Ada");
    assert(error == ErrorCode::good && pointer->value == 1);
    auto less = [](const Entry& left, const Entry& right) { return left.name < right.name; };
    // equal_range 要求范围按相同比较关系排序；相等指比较器等价。
    auto [first, last] = std::equal_range(entries.begin(), entries.end(), Entry{"Reg", 0}, less);
    std::pair deduced{first, 2};
    auto made = std::make_pair(first, 2);
    assert(deduced == made && std::distance(first, last) == 2);
    std::cout << "found=" << pointer->name << ':' << pointer->value << " equal=";
    for (auto it = first; it != last; ++it) std::cout << it->value << ' ';
    std::cout << '\n';
}
