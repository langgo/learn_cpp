// 对应《A Tour of C++》§4.5.4，避免资源泄漏；原书第 47 页。
// 来源说明：补充验证：原书智能指针工厂读取流；本代码用布尔失败输入与对象计数验证清理。
// 用唯一拥有者替代裸拥有指针，并验证异常栈展开仍销毁容器中的派生对象。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

class Shape {
public:
    virtual void draw() const = 0;
    // 基类析构函数必须是虚函数，unique_ptr<Shape> 才能正确调用 Circle 析构减少存活数。
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    // 统计本例已经完整创建的对象；计数只在单线程使用，不代表共享对象自动线程安全。
    Circle() { ++live_; }
    // 每个 Circle 销毁时将存活计数减一；用它观察实际释放，无需打印对象地址。
    ~Circle() override { --live_; }
    void draw() const override { std::cout << "circle\n"; }
    static int live() noexcept { return live_; }
private:
    static int live_;
};
int Circle::live_ = 0;

// 返回值明确把唯一所有权交给调用者；创建完成后立即封装，避免遗漏手动 delete。
std::unique_ptr<Shape> read_shape(bool valid) {
    if (!valid) { throw std::invalid_argument{"invalid shape input"}; }
    return std::unique_ptr<Shape>{new Circle{}};
}

void draw_all(const std::vector<std::unique_ptr<Shape>>& shapes) {
    for (const auto& shape : shapes) { shape->draw(); }
}

int main() {
    try {
        // 容器拥有每个智能指针，智能指针再拥有派生对象，形成明确清理链。
        std::vector<std::unique_ptr<Shape>> shapes;
        shapes.push_back(read_shape(true));
        shapes.push_back(read_shape(true));
        draw_all(shapes);
        // 在失败前确认两个对象确实仍存活，而不是仅凭异常发生推断已有资源。
        assert(Circle::live() == 2);
        // 工厂先抛异常，插入不会发生；展开 try 作用域时 shapes 自动销毁已有对象。
        shapes.push_back(read_shape(false));
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }
    // 核对异常路径也完成清理；原始指针容器析构不会自动提供这种对象删除。
    assert(Circle::live() == 0);
    std::cout << "live=" << Circle::live() << '\n';
}
