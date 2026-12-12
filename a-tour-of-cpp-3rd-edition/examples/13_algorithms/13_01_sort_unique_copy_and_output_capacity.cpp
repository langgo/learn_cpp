// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §13.1，原书第 173—175 页。
#include <cassert>
import std;

struct Entry {
    std::string name;
    int number;
    // 原书未定义 ==；这里按姓名判等，与原书按姓名排序的任务一致。
    bool operator==(const Entry& other) const { return name == other.name; }
};
bool operator<(const Entry& left, const Entry& right)
{
    // 保留原书只按姓名排序；并未增加号码排序键。
    return left.name < right.name;
}
std::list<Entry> sorted_unique(std::vector<Entry>& entries)
{
    std::sort(entries.begin(), entries.end());
    std::list<Entry> result;
    // 输出迭代器负责扩展容器；不能把空链表的 begin 当作可写元素。
    std::unique_copy(entries.begin(), entries.end(), std::back_inserter(result));
    return result;
}
int main()
{
    std::vector<Entry> entries{{"Popper", 2}, {"Hume", 1}, {"Hume", 1}, {"Hume", 3}};
    const auto result = sorted_unique(entries);
    assert(result.size() == 2);
    for (const auto& entry : result)
        std::cout << entry.name << '\n';
    const std::vector<int> separated{1, 2, 1};
    std::vector<int> adjacent_unique;
    std::ranges::unique_copy(separated, std::back_inserter(adjacent_unique));
    assert(adjacent_unique.size() == 3);
    std::cout << "separated duplicates retained=" << adjacent_unique.size() << '\n';
}
