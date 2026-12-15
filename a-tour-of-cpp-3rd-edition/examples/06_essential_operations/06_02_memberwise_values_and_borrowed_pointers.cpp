/*
文件：examples/06_essential_operations/06_02_memberwise_values_and_borrowed_pointers.cpp
示例：成员值复制与借用指针的共享目标
作用：对比坐标的独立成员副本和两个借用句柄对同一个整数的访问。
知识点：
  - 复制 Coordinate 会复制两个整数；复制 BorrowedNumber 只会复制指针地址。
  - 复制裸指针只得到另一个相同地址，不会创建所指对象的副本。
  - 借用指针只使用已有数据，不负责释放；每次访问时原数据必须还在。
背景与标准：
  对应《A Tour of C++》第三版 §6.2；书内第 74 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

struct Coordinate { int x; int y; };

// 使用已有整数，不负责删除；通过指针访问时，整数必须还在，指针也必须有效。
struct BorrowedNumber { int* value; };

int main() {
    Coordinate original{1, 2};

    // 两个 int 成员各自存储，修改 copy.x 不会修改 original.x。
    Coordinate copy{original};
    Coordinate assigned{0, 0};
    assigned = copy;
    copy.x = 9;

    assert(original.x == 1 && assigned.x == 1);

    std::cout << "values=" << original.x << ',' << copy.x << ',' << assigned.x << '\n';

    int number = 3;

    // number 先创建，并一直活到这些访问结束，所以两个指针都还能使用它。
    BorrowedNumber first{&number};
    auto second = first; // 默认复制指针值，不复制所指对象。
    *second.value = 7;

    assert(first.value == second.value && number == 7);

    std::cout << "borrowed target=" << *first.value << '\n';
}
