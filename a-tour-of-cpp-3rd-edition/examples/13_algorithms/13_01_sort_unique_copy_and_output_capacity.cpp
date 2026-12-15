/*
文件：examples/13_algorithms/13_01_sort_unique_copy_and_output_capacity.cpp
示例：排序后按姓名复制相邻唯一条目
作用：把多条 Hume 记录按姓名排序，再复制到链表并去掉相邻重复姓名；另外检查 1、2、1 中两个 1 都保留。
知识点：
  - sort 要能直接跳到不同位置，还要求比较器给出一致的先后关系（严格弱序）。
  - 排序和 == 都只看姓名，使相同姓名排到一起。
  - unique_copy 只跳过相邻重复项；back_inserter 负责向结果容器追加元素。
  - 同名条目的顺序不保证不变，所以不能指定留下哪个号码。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §13.1，原书第 173—175 页。
*/

#include <cassert>

import std;

struct Entry {
    std::string name;
    int number;

    // 原书没写 ==；这里只比较姓名，和原书只按姓名排序的任务对应。
    bool operator==(const Entry& other) const { return name == other.name; }
};

// 这里只按姓名决定先后，不再比较号码。
bool operator<(const Entry& left, const Entry& right)
{
    return left.name < right.name;
}

// 函数会重新排列 entries，再把每个姓名的一条记录复制到新的链表中返回。
// sort 不保证同名条目的原顺序，所以留下哪个号码不能预先确定。
std::list<Entry> sorted_unique(std::vector<Entry>& entries)
{
    std::sort(entries.begin(), entries.end());
    std::list<Entry> result;

    // back_inserter 会向链表追加元素；空链表的 begin 没有元素可写。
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

    // 两个 1 中间还有 2，不算相邻重复；unique_copy 不会先排序，所以三个值都会留下。
    std::ranges::unique_copy(separated, std::back_inserter(adjacent_unique));

    assert(adjacent_unique.size() == 3);

    std::cout << "separated duplicates retained=" << adjacent_unique.size() << '\n';
}
