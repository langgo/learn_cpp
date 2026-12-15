#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>

struct Base {
    virtual ~Base() {
        std::cout << "Base destroyed\n";
    }
    virtual int get() const {
        return 0;
    }
};

struct Derived : Base {
    int value;
    explicit Derived(int number = 7) : value{number} {
    }
    ~Derived() override {
        std::cout << "Derived destroyed\n";
    }
    int get() const override {
        return value;
    }
};

int main() {
    // 标量转换转移同一个完整对象；数组特化有不同的转换条件。
    static_assert(
        std::is_constructible<std::unique_ptr<Base>, std::unique_ptr<Derived>>::value,
        "scalar");
    static_assert(!std::is_constructible<std::unique_ptr<Base[]>,
                                         std::unique_ptr<Derived[]>>::value,
                  "array");
    auto derived = std::make_unique<Derived>(7);
    std::unique_ptr<Base> owner = std::move(derived);
    std::cout << "source empty " << std::boolalpha << !derived << " value "
              << owner->get() << "\n";
    // 虚析构保证经 Base 接口进行正确的标量删除。
}
