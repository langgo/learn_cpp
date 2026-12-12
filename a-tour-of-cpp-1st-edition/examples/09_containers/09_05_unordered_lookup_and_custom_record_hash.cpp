// 最低标准：C++11
// 对应《A Tour of C++》§9.5，原书第 102—103 页。
// 哈希与相等比较的契约，以及无序遍历和唯一键。
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Record {
    std::string name;
    int product_code;
};

// 相等由两个字段共同决定；被存为键之后，不能修改影响哈希或相等结果的字段。
bool operator==(const Record& left, const Record& right)
{
    return left.name == right.name && left.product_code == right.product_code;
}

struct RecordHash {
    std::size_t operator()(const Record& record) const
    {
        // 相等记录的两个字段都相等，因此组合哈希也相同；这是哈希容器要求的必要契约。
        // 哈希相同不代表记录相等，容器还会调用相等比较区分碰撞。
        // 异或组合沿用原书演示；碰撞质量需要测量，不保证分布或具体数值。
        return std::hash<std::string>{}(record.name)
             ^ std::hash<int>{}(record.product_code);
    }
};

int main()
{
    // 哈希查找的平均复杂度为常数，最坏为线性；不要求键排序，也不保证遍历次序随机。
    std::unordered_map<std::string, int> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    // at 查询已有键而不插入；缺失时抛出 out_of_range。
    assert(phone_book.at("David Hume") == 123456);
    std::cout << "David Hume: " << phone_book.at("David Hume") << '\n';
    // 下标会插入缺失键及值初始化的 0；插入若引起重哈希，旧迭代器会失效。
    // 重哈希保留指向已有元素的指针和引用；本例不保存跨修改使用的迭代器。
    std::cout << "missing: " << phone_book["Unknown"] << '\n';
    // 无序容器不保证遍历次序；只把键的副本排序后输出。
    std::vector<std::string> keys;
    for (const auto& entry : phone_book)
        keys.push_back(entry.first);
    // 只排序副本以固定显示结果；不会改变原哈希容器的迭代次序。
    std::sort(keys.begin(), keys.end());
    for (const auto& key : keys)
        std::cout << key << ": " << phone_book.at(key) << '\n';

    std::unordered_set<Record, RecordHash> records;
    // unordered_set 按相等比较保留唯一记录；再次插入相同记录不会增加大小。
    records.insert({"part", 7});
    records.insert({"part", 7});
    records.insert({"part", 8});
    // 验证元素相等语义，不要求不同记录的哈希值互不相同。
    assert(records.size() == 2 && records.count({"part", 7}) == 1);
    std::cout << "distinct records: " << records.size() << '\n';
}
