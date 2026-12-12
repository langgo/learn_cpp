// 对应《A Tour of C++》§4.5，类层次；原书第 42 页。
// 来源说明：所有权对照：原书使用裸拥有指针；本代码改为 unique_ptr，补 const、空值检查和文字画布。
// 形状层次结合接口继承、实现继承和拥有子形状的组合，明确观察指针与所有权。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

struct Point { int x; int y; };

// Shape 给出公共多态接口；中心、移动、绘制和旋转由具体派生类实现。
class Shape {
public:
    virtual Point center() const = 0;
    virtual void move(Point to) = 0;
    virtual void draw() const = 0;
    virtual void rotate(int angle) = 0;
    // unique_ptr<Shape> 删除派生对象时依赖虚析构，随后派生类成员也自动析构。
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    // 圆的表示由中心与半径构成，构造检查半径非负；本例坐标计算保持 int 范围。
    Circle(Point center, int radius) : center_{center}, radius_{radius} {
        if (radius < 0) { throw std::invalid_argument{"negative radius"}; }
    }
    Point center() const override { return center_; }
    void move(Point to) override { center_ = to; }
    void draw() const override {
        std::cout << "circle " << center_.x << ',' << center_.y << " r=" << radius_ << '\n';
    }
    // 圆绕自己的中心旋转不改变轮廓，因此该实现为空操作。
    void rotate(int) override {}
private:
    Point center_;
    int radius_;
};

class Smiley : public Circle {
public:
    // 实现继承复用圆的初始化；unique_ptr 嘴巴默认为空，眼睛 vector 默认为空。
    Smiley(Point center, int radius) : Circle{center, radius} {}
    // 按值参数取得眼睛所有权；拒绝空眼睛，维持后续绘制可安全解引用的约束。
    void add_eye(std::unique_ptr<Shape> eye) {
        if (!eye) { throw std::invalid_argument{"null eye"}; }
        // std::move 不自行释放或转移资源，真正转移在 unique_ptr 移动构造中。
        // 插入失败时局部 eye 仍负责清理；成功后 eyes_ 里的元素拥有对象。
        eyes_.push_back(std::move(eye));
    }
    // 移动赋值释放旧嘴巴，并让成员拥有新对象；空指针允许表示尚未安装嘴巴。
    void set_mouth(std::unique_ptr<Shape> mouth) { mouth_ = std::move(mouth); }
    void move(Point to) override {
        // 将全部子形状平移相同偏移量，再更新圆中心，保持原来的相对位置。
        const Point from = center();
        for (auto& eye : eyes_) { translate(*eye, to.x - from.x, to.y - from.y); }
        if (mouth_) { translate(*mouth_, to.x - from.x, to.y - from.y); }
        Circle::move(to);
    }
    void draw() const override {
        // 限定调用圆的实现绘制脸部轮廓；子形状的 draw 仍通过虚函数选择自己的实现。
        Circle::draw();
        for (const auto& eye : eyes_) { eye->draw(); }
        // 嘴巴允许为空，解引用之前必须检查；原书简化绘制代码省去了这一边界。
        if (mouth_) { mouth_->draw(); }
    }
    void rotate(int angle) override {
        // 本教学实现只接受整圈旋转，未实现任意角度的子形状坐标变换。
        if (angle % 360 != 0) {
            throw std::invalid_argument{"this example supports whole-turn rotations"};
        }
    }
    // wink 是 Smiley 新引入的虚操作，基类不存在相同接口，因此不能标 override。
    virtual void wink(std::size_t index) {
        if (index >= eyes_.size()) { throw std::out_of_range{"eye index"}; }
        std::cout << "wink " << index << '\n';
    }
private:
    static void translate(Shape& shape, int dx, int dy) {
        const Point current = shape.center();
        shape.move({current.x + dx, current.y + dy});
    }
    // 成员容器持有子形状唯一所有权；face 析构会自动销毁眼睛与嘴巴。
    std::vector<std::unique_ptr<Shape>> eyes_;
    std::unique_ptr<Shape> mouth_;
};

// 这里的原始指针只是观察已有对象，不拥有也不删除；调用者保证它们非空且仍存活。
void rotate_all(const std::vector<Shape*>& shapes, int angle) {
    for (Shape* shape : shapes) { shape->rotate(angle); }
}

int main() {
    Smiley face{{0, 0}, 5};
    face.add_eye(std::unique_ptr<Shape>{new Circle{{-1, 1}, 1}});
    face.add_eye(std::unique_ptr<Shape>{new Circle{{1, 1}, 1}});
    face.set_mouth(std::unique_ptr<Shape>{new Circle{{0, -1}, 1}});
    // 基类引用保留 Smiley 动态类型；移动和绘制经公共接口调用，不发生切片。
    Shape& shape = face;
    shape.move({2, 3});
    rotate_all({&shape}, 360);
    shape.draw();
    face.wink(0);
    assert(shape.center().x == 2 && shape.center().y == 3);
}
