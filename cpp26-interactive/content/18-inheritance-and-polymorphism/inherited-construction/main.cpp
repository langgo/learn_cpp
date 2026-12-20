#include <iostream>

struct Base {
    int id;
    explicit Base(int number) : id(number) {
        std::cout << "base " << id << '\n';
    }
};

struct Derived : Base {
    using Base::Base;
    // 继承构造时，这个派生成员仍按自己的默认初值初始化。
    int extra{9};
};

int main() {
    Derived value{7};
    std::cout << value.id << ' ' << value.extra << '\n';
}
