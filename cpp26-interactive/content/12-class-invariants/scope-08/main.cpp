#include <iostream>

class Record;
Record *early_pointer{nullptr};
void print_record(const Record &record);
// 前置声明尚未提供布局；完整定义之后才能创建 Record 对象。
class Record {
  public:
    int value;
};
void print_record(const Record &record) {
    std::cout << "record: " << record.value << "\n";
}

int main() {
    Record record{42};
    print_record(record);
    std::cout << "empty: " << std::boolalpha << (early_pointer == nullptr) << "\n";
}
