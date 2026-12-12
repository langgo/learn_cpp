// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.3，原书第 162—164 页。
#include <cassert>
import std;

struct Entry { std::string name; int number; };

int main()
{
    std::list<Entry> book{{"David Hume", 123456}, {"Karl Popper", 234567}, {"Bertrand Arthur William Russell", 345678}};
    auto found = std::find_if(book.begin(), book.end(), [](const Entry& entry) {
        return entry.name == "Karl Popper";
    });
    assert(found != book.end());
    // 插入节点不移动已有元素，found 仍标识原条目。
    const Entry* retained = &*found;
    book.insert(found, Entry{"Frege", 456789});
    book.erase(book.begin());
    assert(retained == &*found && found->number == 234567);
    for (auto position = book.begin(); position != book.end(); ++position)
        std::cout << position->name << ": " << position->number << '\n';
    book.erase(found);
    // 被删除节点的迭代器已失效，此后不再使用 found 或 retained。
    assert(book.size() == 2);
}
