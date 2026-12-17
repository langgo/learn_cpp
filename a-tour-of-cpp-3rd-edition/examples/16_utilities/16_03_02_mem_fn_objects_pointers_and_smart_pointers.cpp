/*
文件：examples/16_utilities/16_03_02_mem_fn_objects_pointers_and_smart_pointers.cpp
示例：同一个成员适配器接收对象、裸指针和智能指针
作用：用 mem_fn 包装 draw()，通过指针序列和对象引用调用局部 Shape 对象，再调用智能指针独占的另一个 Shape。
知识点：
  - mem_fn 包装成员函数，调用时第一个参数指定操作哪个对象。
  - 同一个包装可以接收对象、普通指针或支持解引用的智能指针，再按 INVOKE 规则调用成员。
  - mem_fn 不接管智能指针的删除职责，调用虚函数时仍选择对应实现。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.3.2（mem_fn()）；书页 217。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

struct Shape {
    int calls = 0;

    virtual ~Shape() = default;

    virtual void draw() { ++calls; std::cout << "draw=" << calls << '\n'; }
};

int main()
{
    Shape local;
    std::vector<Shape*> shapes{&local};
    auto draw = std::mem_fn(&Shape::draw); // 调用虚函数时仍按对象的实际类型选择实现。
    std::for_each(shapes.begin(), shapes.end(), draw);
    draw(local); // 对象引用和指针都可作为第一个参数。
    auto owned = std::make_unique<Shape>();

    // draw 只使用 owned 指向的对象；调用结束后，删除对象仍由 owned 负责。
    draw(owned); // 同样适配可解引用的智能指针。

    assert(local.calls == 2 && owned->calls == 1);
}
