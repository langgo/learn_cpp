// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.1，原书第 157—158 页。
#include <cassert>
import std;

// 条目按值保存姓名；整数号码仅用于容器教学。
struct Entry {
    std::string name;
    int number;
};

int main()
{
    const std::vector<Entry> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}};
    assert(phone_book.size() == 3);
    // 通过 const 引用遍历，不复制字符串，也不修改条目。
    for (const auto& entry : phone_book)
        std::cout << entry.name << ": " << entry.number << '\n';
}
