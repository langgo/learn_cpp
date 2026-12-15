#include <iostream>
#include <type_traits>

struct TracedMember {
    TracedMember() = default;
    TracedMember(const TracedMember &) {
        std::cout << "member copy\n";
    }
};

struct Wrapper {
    TracedMember member;
    // 没有手写复制构造；需要复制 Wrapper 时，编译器定义逐成员版本。
};

struct WithConst {
    const int value{7};
};

struct WithConstructor {
    int value;
    explicit WithConstructor(int number) : value(number) {
    }
};

int main() {
    Wrapper first;
    Wrapper second = first;
    static_cast<void>(second);
    std::cout << "wrapper copied\n";

    WithConst fixed;
    WithConst copied = fixed;
    std::cout << std::boolalpha
              << "const member: " << std::is_copy_constructible<WithConst>::value << ' '
              << std::is_copy_assignable<WithConst>::value << ' ' << copied.value
              << '\n';
    std::cout << "default ctor: "
              << std::is_default_constructible<WithConstructor>::value << '\n';
}
