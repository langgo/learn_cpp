#include <iostream>
#include <memory>
#include <utility>
#include <version>

struct Shape {
    virtual ~Shape() = default;
    virtual int value() const = 0;
    virtual void set(int value) = 0;
};
struct Circle : Shape {
    int radius;
    explicit Circle(int initial) : radius(initial) {
    }
    int value() const override {
        return radius;
    }
    void set(int value) override {
        radius = value;
    }
};

int main() {
#if defined(__cpp_lib_polymorphic)
    std::polymorphic<Shape> first{std::in_place_type<Circle>, 7};
    // 复制实际派生对象，保留动态类型并形成独立状态。
    auto second = first;
    first->set(9);
    std::cout << first->value() << " " << second->value() << "\n";
// 缺少多态值包装时只执行提示，不能据此验证动态类型复制。
#else
    std::cout << "polymorphic unavailable: standard branch not executed\n";
#endif
}
