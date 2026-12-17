/*
文件：examples/05_classes/05_05_01_interface_inheritance_and_shape_factory.cpp
示例：图形接口继承、构造复用与拥有结果的工厂
作用：读取 circle、triangle 和 smiley，创建相应对象，再统一旋转、绘制，并在退出时删除全部图形。
知识点：
  - Shape 规定要有哪些操作，派生类提供实现，虚析构让基类指针也能正确删除对象。
  - Smiley 使用 Circle 的构造和绘制代码，不必再写一份圆的实现。
  - 工厂把释放责任交给返回的 unique_ptr，输入结束时的空结果与错误异常分开处理。
背景与标准：
  对应《A Tour of C++》第三版 §5.5.1；书内第 65 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

class Shape {
public:
    virtual void draw() const = 0;
    
    virtual void rotate(int angle) = 0;

    virtual ~Shape() = default;
};

// 成功构造后的半径为正；非正输入抛出 invalid_argument。
class Circle : public Shape {
public:
    explicit Circle(int radius) : radius_{radius} {
        if (radius <= 0) { throw std::invalid_argument{"radius"}; }
    }

    void draw() const override { std::cout << "circle r=" << radius_ << '\n'; }
    
    void rotate(int) override {}

private:
    int radius_;
};

class Smiley final : public Circle {
public:
    // 直接使用 Circle 的构造函数及半径检查，这就是复用实现的继承。
    using Circle::Circle;

    void draw() const override { Circle::draw(); std::cout << "smiley\n"; }
};

class Triangle final : public Shape {
public:
    void draw() const override { std::cout << "triangle angle=" << angle_ << '\n'; }
    
    void rotate(int angle) override { angle_ += angle; }

private:
    int angle_ = 0;
};

// 成功后返回 unique_ptr，由调用者负责管理图形；读不到种类且 eof() 真、bad() 假时返回空指针。
// 未知种类、缺半径或半径无效都会抛出异常，流抛出的异常也交给调用者。
std::unique_ptr<Shape> read_shape(std::istream& input) {
    std::string kind;
    if (!(input >> kind)) {
        if (input.eof() && !input.bad()) { return {}; }
        throw std::runtime_error{"shape input"};
    }

    // 把管理派生对象的 unique_ptr 转成管理 Shape 的 unique_ptr，仍由它负责删除对象。
    if (kind == "triangle") { return std::make_unique<Triangle>(); }

    // 非 triangle 分支都先读取半径；未知种类的错误也可能先表现为半径输入失败。
    int radius = 0;
    if (!(input >> radius)) { throw std::runtime_error{"missing radius"}; }
    if (kind == "circle") { return std::make_unique<Circle>(radius); }
    if (kind == "smiley") { return std::make_unique<Smiley>(radius); }
    throw std::runtime_error{"unknown shape"};
}

int main() {
    std::istringstream input{"circle 3 triangle smiley 5"};
    std::vector<std::unique_ptr<Shape>> shapes;

    // 只保存成功构造的非空对象，不把 EOF 当成另一个图形。
    while (auto shape = read_shape(input)) { shapes.push_back(std::move(shape)); }

    assert(shapes.size() == 3);

    for (auto& shape : shapes) { shape->rotate(45); shape->draw(); }
} // 每个 unique_ptr 通过虚析构释放实际派生对象。
