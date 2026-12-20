#include <iostream>

template <class Derived> class Base {
  public:
    int apply(int value) const {
        return static_cast<const Derived &>(*this).scale(value);
    }

  private:
    // 将基类子对象的构造、复制和销毁权限留给指定的派生类。
    Base() = default;
    Base(const Base &) = default;
    ~Base() = default;
    friend Derived;
};

class DoubleScale : public Base<DoubleScale> {
  public:
    int scale(int value) const {
        return value * 2;
    }
};

class TripleScale : public Base<TripleScale> {
  public:
    int scale(int input) const {
        return input * 3;
    }
};

int main() {
    const DoubleScale twice;
    const TripleScale thrice;
    std::cout << twice.apply(4) << ' ' << thrice.apply(4) << '\n';
}
