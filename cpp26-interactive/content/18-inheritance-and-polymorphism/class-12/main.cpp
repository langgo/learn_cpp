#include <iostream>
#include <typeinfo>

struct Base {
    virtual ~Base() = default;
};
struct Derived : Base {
    int value{7};
};
struct Other : Base {};

int main() {
    Derived derived;
    Other other;
    Base &base = derived;
    // 指针转换失败返回空；引用转换失败抛 bad_cast。
    auto *success = dynamic_cast<Derived *>(&base);
    auto *failure = dynamic_cast<Derived *>(static_cast<Base *>(&other));
    if (success) {
        std::cout << success->value;
    } else {
        std::cout << "no derived";
    }
    std::cout << " " << std::boolalpha << (failure == nullptr) << "\n";
    std::cout << (typeid(base) == typeid(Derived)) << "\n";
    try {
        static_cast<void>(dynamic_cast<Derived &>(static_cast<Base &>(other)));
    } catch (const std::bad_cast &) {
        std::cout << "bad_cast\n";
    }
}
