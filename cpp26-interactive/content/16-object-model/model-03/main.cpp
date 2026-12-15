#include <iostream>

struct Base {
    virtual void show(int value = 1) const {
        std::cout << "base " << value << "\n";
    }
    virtual ~Base() = default;
};
struct Derived : Base {
    void show(int value = 2) const override {
        std::cout << "derived " << value << "\n";
    }
};

int main() {
    Derived object;
    const Base &view = object;
    // 默认值来自调用处静态可见声明，虚覆盖不会改写它。
    view.show();
    object.show();
    view.show(7);
}
