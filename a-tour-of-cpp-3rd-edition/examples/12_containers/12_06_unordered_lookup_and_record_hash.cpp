/*
文件：examples/12_containers/12_06_unordered_lookup_and_record_hash.cpp
示例：哈希映射的默认值与记录去重
作用：给电话簿插入 Joe；再插入两条 bolt、7 和一条 bolt、8，检查相同记录只留一份，不同编号各自保留。
知识点：
  - unordered_map 的下标访问也可能插入缺少的键。
  - 默认 == 比较每个成员；相等记录的 RecordHash 结果必须相同。
  - 容器用哈希值加 == 判断重复，遍历时不保证按键排序。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §12.6，原书第 165—167 页。
*/

#include <cassert>

import std;

struct Record {
    std::string name;
    int product_code;

    bool operator==(const Record&) const = default;
};

// 相等记录的两个字段都相同，所以哈希结果也相同；是否容易碰撞还要用实际数据测试。
struct RecordHash {
    std::size_t operator()(const Record& record) const
    {
        return std::hash<std::string>{}(record.name) ^ std::hash<int>{}(record.product_code);
    }
};

int main()
{
    std::unordered_map<std::string, int> book{{"David Hume", 123456}, {"Karl Popper", 234567},
                                                    {"Bertrand Arthur William Russell", 345678}};

    // 插入可能让桶重新分组（rehash），旧迭代器就不能再用；指向原元素的指针和引用仍有效。
    const int missing = book["Joe"];

    assert(missing == 0 && book.size() == 4);

    std::unordered_set<Record, RecordHash> records;
    const auto first = records.insert(Record{"bolt", 7});
    const auto second = records.insert(Record{"bolt", 7});

    // 编号也参与 == 比较；bolt、8 和 bolt、7 是不同记录。
    const auto third = records.insert(Record{"bolt", 8});

    assert(first.second && !second.second && third.second);
    assert(RecordHash{}(Record{"bolt", 7}) == RecordHash{}(Record{"bolt", 7}));

    std::cout << "phone entries=" << book.size() << '\n';
    std::cout << "distinct records=" << records.size() << '\n';
}
