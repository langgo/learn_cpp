/*
文件：examples/12_containers/12_06_cpp11_std_hash_specialization.cpp
示例：为自定义记录提供默认哈希
作用：为 Record 写 std::hash 的特化，然后两次插入相同的记录（bolt、7），检查容器只留下一个记录。
知识点：
  - 可以按标准允许的规则，为自己的 Record 类型特化 std::hash。
  - 姓名和编号都相同的记录，必须算出相同的哈希值。
  - 不同记录可以算出同一个哈希值，容器还会用 == 判断是否重复。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §12.6，原书第 165—167 页。
*/

#include <cassert>

import std;

struct Record { std::string name; int product_code; };

// 姓名和编号都相同才算相等；这时 hash 也必须算出相同值。
bool operator==(const Record& left, const Record& right)
{
    return left.name == right.name && left.product_code == right.product_code;
}

namespace std {
// 标准允许在规定条件下为自己定义的 Record 特化 hash。
template<> struct hash<Record> {
    // 相等记录必须得到相同哈希值；不同记录仍可能产生相同的哈希值，容器会再用 == 判断是否重复。
    std::size_t operator()(const Record& record) const
    {
        return hash<std::string>{}(record.name) ^ hash<int>{}(record.product_code);
    }
};
}

int main()
{
    std::unordered_set<Record> records;
    const auto inserted = records.insert(Record{"bolt", 7});
    const auto repeated = records.insert(Record{"bolt", 7});

    assert(inserted.second && !repeated.second && records.size() == 1);

    std::cout << "default hash records=" << records.size() << '\n';
}
