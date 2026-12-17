/*
文件：examples/05_classes/05_05_shape_hierarchy_and_owned_smiley_parts.cpp
示例：图形继承体系与笑脸部件组合所有权
作用：给 Smiley 加上两只眼和嘴部，通过 Shape 引用移动、旋转和绘制，再调用眨眼操作。
知识点：
  - Circle 和 Triangle 各自保存位置，通过 Shape 的虚函数让使用者执行相同操作。
  - Smiley 用 unique_ptr 管理部件，笑脸销毁时会删除全部眼睛和嘴部。
  - 移动会把部件平移相同距离；旋转只调用部件自身的函数，不改变部件中心位置。
  - 绘制先显式调用 Circle 的轮廓函数，再调用各部件的虚函数。
背景与标准：
  对应《A Tour of C++》第三版 §5.5；书内第 63 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

struct Point { int x; int y; };

class Shape {
public:
    virtual Point center() const noexcept = 0;

    virtual void move(Point to) = 0;
    
    virtual void draw() const = 0;
    
    virtual void rotate(int angle) = 0;

    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    Circle(Point center, int radius) : center_{center}, radius_{radius} {
        if (radius <= 0) { throw std::invalid_argument{"radius"}; }
    }

    Point center() const noexcept override { return center_; }
    
    void move(Point to) override { center_ = to; }
    
    void draw() const override { 
        std::cout << "circle " << center_.x << ',' << center_.y << " r=" << radius_ << '\n'; 
    }

    // 圆绕自身中心旋转不改变轮廓，因此这个接口不修改状态。
    void rotate(int) override {}

private:
    Point center_;
    int radius_;
};

class Triangle final : public Shape {
public:
    explicit Triangle(Point center) : center_{center} {}

    Point center() const noexcept override { return center_; }
    
    void move(Point to) override { center_ = to; }
    
    void draw() const override { std::cout << "triangle " << center_.x << ',' << center_.y << '\n'; }
    
    void rotate(int angle) override { angle_ = (angle_ + angle) % 360; }

private:
    Point center_;
    int angle_ = 0;
};

// 复用 Circle 的圆形轮廓，并由成员 unique_ptr 管理眼睛和可选嘴部。
class Smiley final : public Circle {
public:
    // 先创建 Circle 部分，再创建 eyes_ 和 mouth_；中途失败会清理已经创建好的部分。
    Smiley(Point center, int radius) : Circle{center, radius} {}

    // 接收负责删除眼睛的 unique_ptr；空指针抛出 invalid_argument。追加失败时，形参仍持有这只眼睛，并负责删除它。
    void add_eye(std::unique_ptr<Shape> eye) {
        if (!eye) { throw std::invalid_argument{"eye"}; }
        eyes_.push_back(std::move(eye)); // 成功时把所有权移入容器，形参不再拥有这只眼睛。
    }

    // 接收管理新嘴部的 unique_ptr，替换时删除旧嘴部；空指针抛出 invalid_argument。
    void set_mouth(std::unique_ptr<Shape> mouth) {
        if (!mouth) { throw std::invalid_argument{"mouth"}; }
        mouth_ = std::move(mouth); // 移动后形参为空，成员持有新嘴部。
    }

    // 先把全部部件平移同样的距离，再改笑脸中心；位移和新坐标都不能超出 int 的范围。
    void move(Point to) override {
        const Point from = center();
        for (auto& eye : eyes_) { translate(*eye, to.x - from.x, to.y - from.y); }
        if (mouth_) { translate(*mouth_, to.x - from.x, to.y - from.y); }
        Circle::move(to);
    }

    void draw() const override {
        Circle::draw(); // 显式使用基类外轮廓，避免递归虚调用。
        for (const auto& eye : eyes_) { eye->draw(); }
        if (mouth_) { mouth_->draw(); }
    }

    // 这里只让部件绕各自中心旋转，未计算眼睛和嘴部围绕笑脸中心的新位置。
    void rotate(int angle) override {
        for (auto& eye : eyes_) { eye->rotate(angle); }
        if (mouth_) { mouth_->rotate(angle); }
    }

    // 仅接受已有眼睛的下标，越界抛出 out_of_range。
    void wink(std::size_t index) {
        if (index >= eyes_.size()) { throw std::out_of_range{"eye index"}; }
        std::cout << "wink " << index << '\n';
    }

private:
    // 只调用原部件的虚函数读取中心并移动，不删除部件，Smiley 仍负责管理它。
    static void translate(Shape& shape, int dx, int dy) {
        const Point old = shape.center();
        shape.move({old.x + dx, old.y + dy});
    }

    std::vector<std::unique_ptr<Shape>> eyes_;
    // 嘴部可以为空；这个 unique_ptr 销毁时会删除嘴部，不用再手写 delete。
    std::unique_ptr<Shape> mouth_;
};

int main() {
    Smiley face{{0, 0}, 10};
    face.add_eye(std::make_unique<Circle>(Point{-2, 2}, 1));
    face.add_eye(std::make_unique<Circle>(Point{2, 2}, 1));
    face.set_mouth(std::make_unique<Triangle>(Point{0, -2}));
    Shape& interface = face;
    interface.move({10, 10}); interface.rotate(45); interface.draw();

    assert(face.center().x == 10 && face.center().y == 10);

    face.wink(0);
}
