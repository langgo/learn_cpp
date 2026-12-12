// 对应《A Tour of C++》第三版 §5.5；书内第 63 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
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
    void draw() const override { std::cout << "circle " << center_.x << ',' << center_.y << " r=" << radius_ << '\n'; }
    void rotate(int) override {} // 圆绕自身中心旋转不改变轮廓。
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

class Smiley final : public Circle {
public:
    Smiley(Point center, int radius) : Circle{center, radius} {}
    void add_eye(std::unique_ptr<Shape> eye) {
        if (!eye) { throw std::invalid_argument{"eye"}; }
        eyes_.push_back(std::move(eye)); // 接口明确接管所有权。
    }
    void set_mouth(std::unique_ptr<Shape> mouth) {
        if (!mouth) { throw std::invalid_argument{"mouth"}; }
        mouth_ = std::move(mouth); // 替换时自动释放旧嘴部。
    }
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
    void rotate(int angle) override {
        for (auto& eye : eyes_) { eye->rotate(angle); }
        if (mouth_) { mouth_->rotate(angle); }
    }
    void wink(std::size_t index) {
        if (index >= eyes_.size()) { throw std::out_of_range{"eye index"}; }
        std::cout << "wink " << index << '\n';
    }
private:
    static void translate(Shape& shape, int dx, int dy) {
        const Point old = shape.center();
        shape.move({old.x + dx, old.y + dy});
    }
    std::vector<std::unique_ptr<Shape>> eyes_;
    std::unique_ptr<Shape> mouth_; // 成员自动析构，无需手写 delete。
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
