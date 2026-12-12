// 最低标准：C++11
// 对应《A Tour of C++》§9.3，原书第 100—101 页。
// 链表查找仍需遍历；已定位的节点插入、删除保留其他元素位置。
#include <cassert>
#include <iostream>
#include <list>
#include <string>

struct Entry {
    std::string name;
    int number;
};

// list 没有数字下标；按姓名查询仍是从头检查的线性遍历。
// 只读引用不复制链表；返回 0 只是本例约定的未找到标记。
int get_number(const std::list<Entry>& book, const std::string& name)
{
    for (const auto& entry : book)
        if (entry.name == name)
            return entry.number;
    return 0;
}

int main()
{
    // 双向链表适合保留未删除节点的位置；短小序列仍可能由 vector 遍历得更快。
    std::list<Entry> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    auto kept = phone_book.begin();
    // 在 kept 指向的 David Hume 之前插入；插入不搬动 David Hume，kept 仍指向原节点。
    phone_book.insert(kept, {"John Marwood Cleese", 123456});
    // end 是尾后位置：可作为插入位置表示追加，不能作为单元素 erase 的目标。
    phone_book.insert(phone_book.end(), {"Linus", 234});
    // 比较尾后标记之后才使用 -> 访问条目；不解引用 end，也不递增 end。
    for (auto position = phone_book.begin(); position != phone_book.end();
         ++position) {
        if (position->name == "Karl Popper") {
            // 删除会销毁该节点，只使指向它的迭代器、指针与引用失效。
            phone_book.erase(position);
            break; // 不再使用刚刚失效的迭代器。
        }
    }
    // 验证其他节点插入、删除后，已保存的位置仍有效；不据此断言链表的内存布局。
    assert(kept->name == "David Hume");
    assert(phone_book.size() == 4);
    std::cout << "found: " << get_number(phone_book, "David Hume")
              << ", missing: " << get_number(phone_book, "Unknown") << '\n';
    for (const auto& entry : phone_book)
        std::cout << entry.name << ": " << entry.number << '\n';
}
