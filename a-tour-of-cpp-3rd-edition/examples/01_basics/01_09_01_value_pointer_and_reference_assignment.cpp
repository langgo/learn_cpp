/*
文件：examples/01_basics/01_09_01_value_pointer_and_reference_assignment.cpp
示例：值复制、地址复制与引用赋值
作用：分别给整数、指针和引用赋值，观察整数值、指针指向和引用绑定会怎样变化。
知识点：
  - 整数赋值复制值，两个整数仍可分别修改。
  - 指针赋值复制指针值，两个独立指针可以指向同一对象。
  - 引用初始化时绑定对象，随后赋值修改该对象，不重新绑定引用。
背景与标准：
对应《A Tour of C++》第 3 版 §1.9.1，原书第 17–18 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

#include <cassert>

import std;

int main()
{
    int x{2};
    int y{3};
    x = y;
    x = 99;

    assert(y == 3);

    std::cout << "value copy = " << x << ',' << y << '\n';

    int* pointer{&x};
    int* other{&y};

    // 把 other 的指针值复制到 pointer 后，两者都指向 y；两个指针仍可分别赋值。
    pointer = other;

    assert(pointer == other);

    // 两个指针都指向 y；*pointer = 8 修改 y，不改变指针指向。
    *pointer = 8;

    std::cout << "shared target = " << *pointer << ',' << *other << '\n';

    // 让 pointer 改为指向 x；other 仍指向 y。
    pointer = &x;

    assert(other == &y);

    int& reference{x};
    int& other_reference{y};

    // reference 仍绑定 x；这里读取 y 的当前值，写入 x。
    reference = other_reference;

    assert(&reference == &x && x == 8);

    std::cout << "reference assignment = " << x << ',' << y << '\n';
}
