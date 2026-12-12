// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §12.6，原书第 165—167 页。
#include <cassert>
import std;

struct Record {
    std::string name;
    int product_code;
    bool operator==(const Record&) const = default;
};
struct RecordHash {
    std::size_t operator()(const Record& record) const
    {
        // 相等对象各字段相等，因而组合结果相等；质量仍需实测。
        return std::hash<std::string>{}(record.name) ^ std::hash<int>{}(record.product_code);
    }
};

int main()
{
    std::unordered_map<std::string, int> book{{"David Hume", 123456}, {"Karl Popper", 234567},
                                                    {"Bertrand Arthur William Russell", 345678}};
    const int missing = book["Joe"];
    assert(missing == 0 && book.size() == 4);
    std::unordered_set<Record, RecordHash> records;
    const auto first = records.insert(Record{"bolt", 7});
    const auto second = records.insert(Record{"bolt", 7});
    const auto third = records.insert(Record{"bolt", 8});
    assert(first.second && !second.second && third.second);
    assert(RecordHash{}(Record{"bolt", 7}) == RecordHash{}(Record{"bolt", 7}));
    std::cout << "phone entries=" << book.size() << '\n';
    std::cout << "distinct records=" << records.size() << '\n';
}
