/*
文件：examples/12_containers/12_03_list_search_insert_erase_and_stable_elements.cpp
示例：链表插删与未删除节点的稳定性
作用：找到 Popper，先在它前面插入 Frege，再删掉首条。检查 Popper 的地址没变，最后删除 Popper。
知识点：
  - list 要逐条找姓名，不能直接用下标访问第几个元素。
  - 在已知位置插入节点，不会搬走其他节点里的元素。
  - 删掉某个节点后，指向该节点的迭代器和指针都不能再用。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §12.3，原书第 162—164 页。
*/

#include <cassert>

import std;

struct Entry { std::string name; int number; };

int main()
{
    std::list<Entry> book{{"David Hume", 123456}, {"Karl Popper", 234567}, {"Bertrand Arthur William Russell", 345678}};

    // find_if 要从头逐条找姓名；找到位置后插入很快，不代表查找本身也很快。
    auto found = std::find_if(book.begin(), book.end(), [](const Entry& entry) {
        return entry.name == "Karl Popper";
    });

    assert(found != book.end());

    // 插入 Frege 不会搬走 Popper，found 仍指向 Popper。
    const Entry* retained = &*found;
    book.insert(found, Entry{"Frege", 456789});
    book.erase(book.begin());

    assert(retained == &*found && found->number == 234567);

    for (auto position = book.begin(); position != book.end(); ++position)
        std::cout << position->name << ": " << position->number << '\n';

    book.erase(found);

    // Popper 已被删掉，found 和 retained 都不能再用来访问它。
    assert(book.size() == 2);
}
