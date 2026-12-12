// 对应《A Tour of C++》§4.6.5，禁止操作；原书第 55 页。
// 来源说明：克隆补充：原书删除操作并建议虚 clone，本代码补全默认构造、虚析构与克隆实现。
// 显式禁止多态基类的复制和移动，需要复制时经虚 clone 重建完整派生对象。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <memory>
#include <type_traits>

class Shape {
public:
    // 声明复制、移动构造会影响默认构造生成，因此明确保留派生类初始化基类所需的默认构造。
    Shape() = default;
    // 禁止按值复制基类部分，避免切片和不完整的派生状态复制。
    Shape(const Shape&) = delete;
    Shape& operator=(const Shape&) = delete;
    // 同样明确禁止移动；不能只依赖用户声明析构阻止隐式移动，因为右值仍可能选择复制。
    Shape(Shape&&) = delete;
    Shape& operator=(Shape&&) = delete;
    // clone 返回基类唯一拥有指针；最终销毁须经虚析构清理实际派生类型。
    virtual ~Shape() = default;
    // 克隆是多态操作，由派生类决定完整复制语义；返回值同时声明新对象所有权。
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual int radius() const = 0;
};

class Circle : public Shape {
public:
    // 构造函数要求半径非负；这里仅用调试断言检查，本例传入合法值 5。
    explicit Circle(int radius) : radius_{radius} { assert(radius >= 0); }
    int radius() const override { return radius_; }
    std::unique_ptr<Shape> clone() const override {
        // 基类复制已删除，不能直接默认复制 Circle；用自身状态重新构造一个完整派生对象。
        return std::unique_ptr<Shape>{new Circle{radius_}};
    }
private:
    int radius_;
};

int main() {
    static_assert(!std::is_copy_constructible<Circle>::value, "copy disabled");
    // 编译时核对删除的基类操作确实使派生类不可按值移动；clone 仍可独立提供复制能力。
    static_assert(!std::is_move_constructible<Circle>::value, "move disabled");
    Circle original{5};
    const auto copied = original.clone();
    // get 只是观察指针；确认不同对象身份和相同状态，资源仍由 copied 自动释放。
    assert(copied.get() != &original && copied->radius() == original.radius());
    std::cout << "original radius=" << original.radius() << '\n';
    std::cout << "clone radius=" << copied->radius() << '\n';
    std::cout << "distinct objects=true\n";
}
