#include <iostream>

struct Shape {
    virtual const char *name() const {
        return "shape";
    }
    virtual ~Shape() = default;
};
struct Circle : Shape {
    int radius{5};
    const char *name() const override {
        return "circle";
    }
};
void observe(const Shape &value) {
    std::cout << value.name() << "\n";
}
// 按值接收会构造独立的 Shape，派生部分不被保存。
void sliced(Shape value) {
    std::cout << value.name() << "\n";
}

int main() {
    Circle circle;
    observe(circle);
    sliced(circle);
    std::cout << circle.radius << "\n";
}
