#include <iostream>

struct Base {
    Base() {
        announce("base ctor: ");
    }
    virtual ~Base() {
        announce("base dtor: ");
    }
    virtual void announce(const char *phase) const {
        std::cout << phase << "base\n";
    }
};
struct Derived : Base {
    Derived() {
        announce("derived ctor: ");
    }
    ~Derived() override {
        announce("derived dtor: ");
    }
    void announce(const char *phase) const override {
        std::cout << phase << "derived\n";
    }
};

int main() {
    // 标签标出调用阶段；虚函数输出标出这一阶段实际选择的实现。
    Derived object;
    const Base &view = object;
    view.announce("main: ");
}
