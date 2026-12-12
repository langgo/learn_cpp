// 对应《A Tour of C++》第三版 §5.5.1；书内第 65 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

class Shape {
public:
    virtual void draw() const = 0;
    virtual void rotate(int angle) = 0;
    virtual ~Shape() = default;
};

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
    using Circle::Circle; // 复用基类构造，是实现继承。
    void draw() const override { Circle::draw(); std::cout << "smiley\n"; }
};

class Triangle final : public Shape {
public:
    void draw() const override { std::cout << "triangle angle=" << angle_ << '\n'; }
    void rotate(int angle) override { angle_ += angle; }
private:
    int angle_ = 0;
};

std::unique_ptr<Shape> read_shape(std::istream& input) {
    std::string kind;
    if (!(input >> kind)) {
        if (input.eof() && !input.bad()) { return {}; }
        throw std::runtime_error{"shape input"};
    }
    if (kind == "triangle") { return std::make_unique<Triangle>(); }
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
