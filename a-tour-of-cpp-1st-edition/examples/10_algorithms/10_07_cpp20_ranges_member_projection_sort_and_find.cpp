// 最低标准：C++20；本例是原书 C++11 内容之后的补充。
// 对应《A Tour of C++》§10.7，原书第 115 页。
// C++20 ranges 与成员投影补充；原书 C++11 没有这些接口。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <ranges>
#include <string>
#include <vector>

struct Entry {
    std::string name;
    int number;
};

int main()
{
    std::vector<Entry> entries{{"Grace", 456}, {"Ada", 123}};
    // C++20 范围重载直接接收左值 vector；{} 选择默认 ranges 比较器。
    // 投影先取姓名再比较，因此不要求 Entry 自己定义 <；排序仍要求随机访问。
    std::ranges::sort(entries, {}, &Entry::name); // 按成员投影排序。
    assert(entries.front().name == "Ada");
    for (const auto& entry : entries)
        std::cout << entry.name << ": " << entry.number << '\n';
    // find 也先投影姓名，但用相等比较查找，与 sort 的比较等价判定不同。
    // 结果位置借用 entries 的元素；左值容器仍存在且之后未做使迭代器失效的修改。
    // 临时的非借用范围可能使结果类型变为 dangling，不能照此解引用。
    const auto found = std::ranges::find(entries, std::string{"Grace"}, &Entry::name);
    // 范围算法仍以末尾表示未找到，范围接口没有取消解引用前的边界判断。
    assert(found != entries.end());
    std::cout << "found: " << found->number << '\n';
}
