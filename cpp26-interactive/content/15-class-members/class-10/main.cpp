#include <iostream>

struct Base {
    virtual int code() const {
        return 1;
    }
    void show(int) const {
        std::cout << "int\n";
    }
    virtual ~Base() = default;
};
struct Derived final : Base {
    int code() const override final {
        return 2;
    }
    // 恢复基类重载，再让重载决议选择更匹配的参数。
    using Base::show;
    void show(double) const {
        std::cout << "double\n";
    }
};

int main() {
    Derived object;
    object.show(3);
    object.show(3.5);
    const Base &base = object;
    std::cout << base.code() << "\n";
}
