// 对应《A Tour of C++》§14.4（Bibliography）；原书第 166 页。
// 从书目中的标准与算法资料回到具体契约：稳定排序保留比较等价元素的原顺序。

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// key 决定排序关系，label 记录原位置；不同 label 的记录仍可以在比较器下等价。
struct Entry {
    int key;
    char label;
};

int main()
{
    std::vector<Entry> entries{{2, 'a'}, {1, 'b'}, {2, 'c'}};
    // stable_sort 保证等价元素的相对顺序不变；普通 sort 不提供这个保证。
    // vector 提供算法所需的随机访问迭代器，算法会重排元素，但不改变容器的元素数量。
    std::stable_sort(entries.begin(), entries.end(), [](const Entry& first, const Entry& second) {
        // 整数 < 构成严格弱序；比较等价是两个方向的“小于”比较都为假，而不是必须所有成员相等。
        return first.key < second.key;
    });
    // 先检查键 1 排到前面，再检查两个键 2 的 a、c 保留原顺序，验证稳定性契约。
    assert(entries[0].label == 'b' && entries[1].label == 'a' && entries[2].label == 'c');
    std::cout << "stable order:";
    for (const auto& entry : entries) std::cout << ' ' << entry.key << entry.label;
    std::cout << '\n';
}
