#include <iostream>

struct Shape {
    // 通过基类指针删除派生对象时，虚析构使析构链正确执行。
    virtual ~Shape() = default;
    virtual const char *name() const {
        return "shape";
    }
};
struct Circle : Shape {
    const char *name() const override {
        return "circle";
    }
};

int main() {
    Circle circle;
    // 引用保留实际派生对象，虚调用据此选择实现，避免按值切片。
    const Shape &shape = circle;
    std::cout << shape.name() << "\n";
}
