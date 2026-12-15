/*
文件：examples/12_containers/12_05_map_lookup_insertion_and_order.cpp
示例：有序映射中的查询与缺失键插入
作用：先用 find 查 Joe，再用下标查 Joe，观察只有下标访问插入新条目。把号码改掉后按姓名顺序输出。
知识点：
  - find 没找到时返回 end，不会插入新条目。
  - book["Joe"] 没找到键时会插入 Joe，这里的整数初值为零。
  - map 按键的比较顺序遍历，不能通过条目直接修改键。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §12.5，原书第 164—165 页。
*/

#include <cassert>

import std;

int main()
{
    std::map<std::string, int> book{{"David Hume", 123456}, {"Karl Popper", 234567},
                                          {"Bertrand Arthur William Russell", 345678}};
    const auto before = book.size();
    const auto missing = book.find("Joe");

    assert(missing == book.end() && book.size() == before);

    // Joe 不在电话簿里，所以下标访问会插入 Joe，并把整数号码设为零。
    const int number = book["Joe"];

    assert(number == 0 && book.size() == before + 1);

    std::cout << "inserted default=" << number << '\n';

    book.at("Joe") = 345678;

    // 默认按字符串的字典序输出姓名；不会按插入的先后顺序输出。
    for (const auto& entry : book)
        std::cout << entry.first << ": " << entry.second << '\n';
}
