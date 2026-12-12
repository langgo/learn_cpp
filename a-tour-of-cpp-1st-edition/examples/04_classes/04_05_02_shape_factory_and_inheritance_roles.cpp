// 对应《A Tour of C++》§4.5.2，层次的两种收益；原书第 46 页。
// 来源说明：工厂对照：保留三种形状与45度旋转，几何读取被简化，提前使用唯一所有权。
// 区分形状公共接口与圆的实现复用；工厂选择具体类型，使用层保持统一。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// 工厂把输入名字映射为作用域枚举 Kind 的枚举项；类型清单属于创建逻辑，而非通用绘制逻辑。
enum class Kind { circle, triangle, smiley };

// 接口继承让不同形状能统一存放并调用；虚析构保证基类智能指针删除派生对象。
class Shape {
public:
    virtual void draw() const = 0;
    virtual void rotate(int angle) = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    // 圆的具体表示和约束由构造建立，拒绝负半径；构造失败不产生有效对象。
    explicit Circle(int radius) : radius_{radius} {
        if (radius < 0) { throw std::invalid_argument{"negative radius"}; }
    }
    void draw() const override { std::cout << "circle r=" << radius_ << '\n'; }
    void rotate(int) override {}
private:
    int radius_;
};

class Triangle : public Shape {
public:
    void draw() const override { std::cout << "triangle angle=" << angle_ << '\n'; }
    // 文字画布只保存方向角，演示旋转接口的不同实现；本例相加不会溢出 int。
    void rotate(int angle) override { angle_ = (angle_ + angle) % 360; }
private:
    int angle_ = 0;
};

class Smiley : public Circle {
public:
    // 实现继承复用圆的表示和构造；这个工厂示例省去眼睛、嘴巴，完整组合见 §4.5。
    explicit Smiley(int radius) : Circle{radius} {}
    void draw() const override {
        // 显式复用圆的轮廓绘制，再补笑脸行为；与 Shape 公共接口的虚派发职责不同。
        Circle::draw();
        std::cout << "smile\n";
    }
};

// 工厂可知道具体类型，返回值则通过基类接口表达对象，并传递唯一所有权。
std::unique_ptr<Shape> read_shape(std::istream& input) {
    std::string name;
    if (!(input >> name)) {
        // 本例输入结束以空智能指针表示；缺失必要数据、未知名字则通过异常报告。
        if (input.eof()) { return {}; }
        throw std::runtime_error{"cannot read shape"};
    }
    Kind kind;
    if (name == "circle") { kind = Kind::circle; }
    else if (name == "triangle") { kind = Kind::triangle; }
    else if (name == "smiley") { kind = Kind::smiley; }
    else { throw std::invalid_argument{"unknown shape"}; }
    switch (kind) {
    case Kind::circle:
    case Kind::smiley: {
        int radius = 0;
        // 先完整读取必要数据，再创建对象，避免把失败输入当成有效形状。
        if (!(input >> radius)) { throw std::runtime_error{"missing radius"}; }
        // C++11 将新对象立即交给 unique_ptr 管理；C++14 可用 make_unique 替代这种创建写法。
        if (kind == Kind::circle) { return std::unique_ptr<Shape>{new Circle{radius}}; }
        return std::unique_ptr<Shape>{new Smiley{radius}};
    }
    case Kind::triangle:
        return std::unique_ptr<Shape>{new Triangle{}};
    }
    throw std::logic_error{"unhandled shape kind"};
}

// 只读集合引用不复制也不接管指针；无需知道每个元素实际属于哪种形状。
void draw_all(const std::vector<std::unique_ptr<Shape>>& shapes) {
    for (const auto& shape : shapes) { shape->draw(); }
}

int main() {
    std::istringstream input{"circle 2 triangle smiley 3"};
    std::vector<std::unique_ptr<Shape>> shapes;
    // 成功读取才移动所有权入容器；读取或插入失败时，已有拥有者仍负责释放对象。
    while (auto shape = read_shape(input)) { shapes.push_back(std::move(shape)); }
    assert(shapes.size() == 3);
    // 通过统一接口选择各自覆盖函数，main 结束时容器销毁全部拥有的形状。
    for (auto& shape : shapes) { shape->rotate(45); }
    draw_all(shapes);
}
