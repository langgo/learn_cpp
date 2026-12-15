#include <iostream>

struct Base {
  protected:
    int value{7};
};

struct Derived : Base {
    void set_other(Derived &other) {
        // 在 Derived 中经 Derived 对象访问继承的 protected 成员。
        other.value = 9;
    }
    int read() const {
        return value;
    }
};

int main() {
    Derived first;
    Derived second;
    first.set_other(second);
    std::cout << first.read() << ' ' << second.read() << '\n';
}
