// 最低标准：C++11
// 对应《A Tour of C++》§9.1，原书第 95 页。
// 用电话簿说明容器保存对象、遍历处理对象的职责。
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// 每个条目按值拥有姓名和号码；int 只是教学简化，不覆盖真实号码格式。
struct Entry {
    std::string name;
    int number;
};

int main()
{
    // 普通 vector<Entry> 连续保存条目，并在自身析构时销毁元素、释放存储。
    // 对顺序遍历先选择 vector；改用其他容器应有具体需求或测量依据。
    const std::vector<Entry> phone_book{
        {"David Hume", 123456},
        {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    // size 统计已构造的元素，不是分配容量；三个初始化条目形成三个元素。
    assert(phone_book.size() == 3);
    // 容器保存对象，遍历负责处理这些对象。
    // const 引用避免复制 Entry 及其字符串，也禁止在遍历中通过 entry 修改元素。
    for (const auto& entry : phone_book)
        std::cout << entry.name << ": " << entry.number << '\n';
}
