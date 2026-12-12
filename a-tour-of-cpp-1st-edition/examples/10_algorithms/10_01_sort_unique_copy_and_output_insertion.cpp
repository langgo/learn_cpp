// 最低标准：C++11
// 对应《A Tour of C++》§10.1，原书第 107—108 页。
// 区分排序与相邻去重的判定，并用插入迭代器提供输出空间。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <list>
#include <string>
#include <vector>

struct Entry {
    std::string name;
    int number;
};

// 排序关系只比较姓名，并满足严格弱序；不能用 <= 代替这里的 <。
bool operator<(const Entry& left, const Entry& right)
{
    return left.name < right.name;
}

// 同名不同号按 < 等价，却不满足这里的 ==；比较等价和元素相等是两种判定。
bool operator==(const Entry& left, const Entry& right)
{
    return left.name == right.name && left.number == right.number;
}

std::list<Entry> unique_entries(std::vector<Entry>& entries)
{
    // 输入是 [begin, end) 半开范围；sort 改变元素顺序，但不改变元素数，也不保证稳定排序。
    std::sort(entries.begin(), entries.end());
    std::list<Entry> result;
    // unique_copy 用 == 只跳过相邻重复项；本例数据排序后，重复项相邻。
    // 空链表的 begin 不能提供可覆盖的输出元素；back_inserter 把赋值转为 push_back。
    // 若同名不同号码的重复项可能交错，仅按姓名排序不能保证完整去重。
    std::unique_copy(entries.begin(), entries.end(), std::back_inserter(result));
    // 按值返回独立容器，允许拷贝消除或移动；不会返回指向局部链表的引用。
    return result;
}

int main()
{
    // 此数据中同名条目的号码相同，按姓名排序即可使重复条目相邻。
    std::vector<Entry> entries{{"Grace", 456}, {"Ada", 123}, {"Ada", 123}};
    const auto result = unique_entries(entries);
    // 源容器仍有三个元素；去重只选择输出项，不会从源容器删除节点。
    assert(entries.size() == 3 && result.size() == 2);
    for (const auto& entry : result)
        std::cout << entry.name << ": " << entry.number << '\n';
    std::cout << "source size: " << entries.size()
              << ", result size: " << result.size() << '\n';
}
