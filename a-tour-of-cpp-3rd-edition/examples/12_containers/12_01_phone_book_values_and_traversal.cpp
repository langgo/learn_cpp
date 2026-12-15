/*
文件：examples/12_containers/12_01_phone_book_values_and_traversal.cpp
示例：按值保存和只读遍历电话簿
作用：把 Hume、Popper、Russell 的姓名和整数号码放进 vector，检查共有三条，再按保存顺序输出。
知识点：
  - vector 保存自己的 Entry 对象，每条记录的 string 负责保存姓名。
  - 用 const 引用读取每条记录，不复制姓名，也不能修改记录。
  - 这里从头读到尾，不在遍历过程中插入或删除元素。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §12.1，原书第 157—158 页。
*/

#include <cassert>

import std;

// 每条记录保存自己的姓名字符串；这里用整数号码只是为了讲解容器。
struct Entry {
    std::string name;
    int number;
};

int main()
{
    // 电话簿是 const 对象，所以循环里只能读取记录。
    const std::vector<Entry> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}};
    assert(phone_book.size() == 3);

    // entry 引用当前记录，不复制姓名；const 禁止通过它修改记录。
    for (const auto& entry : phone_book)
        std::cout << entry.name << ": " << entry.number << '\n';
}
