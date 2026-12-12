// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.6，原书第 165—167 页。
#include <cassert>
import std;

struct Record { std::string name; int product_code; };
bool operator==(const Record& left, const Record& right)
{
    return left.name == right.name && left.product_code == right.product_code;
}
namespace std {
// 针对程序定义类型的标准模板特化是允许的扩展点。
template<> struct hash<Record> {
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
