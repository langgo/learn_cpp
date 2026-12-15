/*
文件：examples/12_containers/12_02_01_value_elements_and_polymorphic_ownership.cpp
示例：值元素的独立性与多态对象的所有权
作用：先把 7 放进 vector，再把原变量改为 99，观察副本仍是 7；随后保存两种形状并输出边数。
知识点：
  - push_back 把整数值复制进容器，修改原变量不会改变这个副本。
  - unique_ptr 负责删除形状对象，虚函数调用会执行实际形状的实现。
  - 通过 Shape 指针删除派生对象，需要基类有虚析构函数。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
  对应《A Tour of C++》第三版 §12.2.1，原书第 160—161 页。
*/

#include <cassert>

import std;

struct Shape {
    // 最后会通过 Shape* 删除形状；虚析构函数确保派生对象也正确销毁。
    virtual ~Shape() = default;

    virtual int sides() const = 0;
};

struct Triangle : Shape {
    int sides() const override { return 3; }
};

struct Square : Shape {
    int sides() const override { return 4; }
};

int main()
{
    int source = 7;
    std::vector<int> values;

    // 这里复制 source 的值；以后改 source 不会改到容器里的整数。
    values.push_back(source);
    source = 99;

    assert(values[0] == 7);

    std::cout << "stored=" << values[0] << " source=" << source << '\n';

    // 容器销毁时会销毁 unique_ptr，再由它删除对应的派生对象。
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Triangle>());
    shapes.push_back(std::make_unique<Square>());

    assert(shapes[0]->sides() == 3 && shapes[1]->sides() == 4);

    for (const auto& shape : shapes)
        std::cout << "sides=" << shape->sides() << '\n';
}
