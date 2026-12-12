// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §12.5，原书第 164—165 页。
#include <cassert>
import std;

int main()
{
    std::map<std::string, int> book{{"David Hume", 123456}, {"Karl Popper", 234567},
                                          {"Bertrand Arthur William Russell", 345678}};
    const auto before = book.size();
    const auto missing = book.find("Joe");
    assert(missing == book.end() && book.size() == before);
    // 下标查找缺失键时插入映射值零。
    const int number = book["Joe"];
    assert(number == 0 && book.size() == before + 1);
    std::cout << "inserted default=" << number << '\n';
    book.at("Joe") = 345678;
    for (const auto& entry : book)
        std::cout << entry.first << ": " << entry.second << '\n';
}
