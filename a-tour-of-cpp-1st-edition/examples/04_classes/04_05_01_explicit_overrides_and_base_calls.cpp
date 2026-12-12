// 对应《A Tour of C++》§4.5.1，显式覆盖；原书第 45 页。
// 来源说明：覆盖补充：原书完整 Smiley 有 move/draw/rotate；本代码缩为绘制继承链。
// 用 override 明确覆盖意图；区分调用基类实现与新增虚操作。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>

class Shape {
public:
    // const 是覆盖签名的一部分；派生函数漏写 const 就不会覆盖这一函数。
    virtual void draw() const = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    // override 要求存在匹配的基类虚函数；函数名拼错或参数不匹配时，编译器会拒绝声明。
    void draw() const override { std::cout << "circle\n"; }
};

class Smiley : public Circle {
public:
    void draw() const override {
        // 限定名直接复用基类绘制，再加笑脸行为；此处不是重新经虚调用选择 Smiley。
        Circle::draw();
        std::cout << "smile\n";
    }
    // wink 首次引入虚接口，基类没有可供覆盖的对应函数，使用 virtual 而不是 override。
    virtual void wink(int eye) {
        // 本例眼编号前置条件只由调试断言检查；不在此实现完整眼睛集合和边界管理。
        assert(eye >= 0);
        std::cout << "wink " << eye << '\n';
    }
};

int main() {
    Smiley smiley;
    // 经只读 Shape 引用调用，仍选择 Smiley 的 const draw 覆盖实现。
    const Shape& shape = smiley;
    shape.draw();
    smiley.wink(1);
}
