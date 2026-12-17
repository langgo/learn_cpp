/*
文件：examples/16_utilities/16_03_01_lambda_adapts_polymorphic_member_calls.cpp
示例：用 lambda 让算法调用每个形状的 draw()
作用：遍历指向圆和正方形的基类指针，分别调用 draw()，并检查两个派生对象各被调用一次。
知识点：
  - for_each 只会调用 f(x)，lambda 再把它改成 x->draw()。
  - 通过 Shape* 调用虚函数时，圆调用 Circle::draw，正方形调用 Square::draw。
  - 指针序列只引用 main 中的形状，不负责删除它们。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.3.1（Lambdas as Adaptors）；书页 216。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

struct Shape {
    virtual ~Shape() = default;

    virtual void draw() = 0;
};

struct Circle : Shape {
    int calls = 0;

    void draw() override { ++calls; std::cout << "circle\n"; }
};

struct Square : Shape {
    int calls = 0;

    void draw() override { ++calls; std::cout << "square\n"; }
};

int main()
{
    Circle circle;
    Square square;
    std::vector<Shape*> shapes{&circle, &square}; // 只引用仍在作用域内的局部对象，不负责删除。

    // 两个指针都指向仍在作用域内的局部对象；lambda 调用 draw() 时仍选择对应派生类的实现。
    std::for_each(shapes.begin(), shapes.end(), [](Shape* shape) {
        shape->draw(); // 算法调用 f(x)，lambda 转为 x->draw()。
    });

    assert(circle.calls == 1 && square.calls == 1);
}
