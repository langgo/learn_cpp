// 最低标准：C++11
// 对应《A Tour of C++》§9.2.1，原书第 98 页。
// 按值插入与通过拥有型指针保留多态对象。
#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

class Shape {
public:
    // unique_ptr<Shape> 经基类指针删除派生对象，需要虚析构函数完成派生部分析构。
    virtual ~Shape() = default;
    // Shape 是抽象类，不能按 Shape 值创建元素；非抽象基类按值存派生对象也会切片。
    virtual int sides() const = 0;
};

class Triangle : public Shape {
public:
    int sides() const override { return 3; }
};

class Square : public Shape {
public:
    int sides() const override { return 4; }
};

int main()
{
    int number = 7;
    std::vector<int> values;
    // 左值插入复制整数值；容器元素不引用 number，后面的赋值只改变原整数。
    values.push_back(number);
    number = 9;
    assert(values[0] == 7);
    std::cout << "source: " << number << ", element: " << values[0] << '\n';

    // C++11 没有 make_unique；unique_ptr 立即接管 new 创建的对象。
    // 容器连续保存的是 unique_ptr 包装，不要求各个派生对象地址连续。
    // 每个包装拥有对象；raw Shape* 也能保留多态，但不会自动负责释放。
    std::vector<std::unique_ptr<Shape>> shapes;
    // 临时 unique_ptr 以移动方式插入；容器销毁包装时会释放对应形状对象。
    // 后续 C++14 可用 make_unique 创建拥有者；本例保留 C++11 写法。
    shapes.push_back(std::unique_ptr<Shape>{new Triangle});
    shapes.push_back(std::unique_ptr<Shape>{new Square});
    // 引用避免复制不可复制的 unique_ptr；虚调用按对象动态类型选择实现。
    for (const auto& shape : shapes)
        std::cout << "sides: " << shape->sides() << '\n';
}
