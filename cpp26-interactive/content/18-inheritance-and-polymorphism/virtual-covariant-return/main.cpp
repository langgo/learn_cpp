#include <iostream>

struct Base {
    virtual ~Base() = default;
    virtual Base &self() {
        std::cout << "Base::self ";
        return *this;
    }
};

struct Derived final : Base {
    Derived &self() override {
        std::cout << "Derived::self ";
        return *this;
    }
};

void show(const Base &) {
    std::cout << "Base\n";
}

void show(const Derived &) {
    std::cout << "Derived\n";
}

int main() {
    Derived derived;
    Base &base = derived;
    // 虚调用与外层重载分两步决定，外层使用表达式的静态类型。
    show(base.self());
    show(derived.self());
    show(derived.Base::self());
}
