// 教学补充：前置与后置 operator++ 的参数、返回类型及状态变化。
// 最低标准：C++11；默认按 C++23 验证，示例数值均在 int 可表示范围内。

#include <cassert>
#include <iostream>
#include <type_traits>
#include <utility>

class Counter {
public:
    explicit Counter(int value) : value_{value} {}

    Counter& operator++()
    {
        ++value_;
        return *this;
    }

    Counter operator++(int)
    {
        Counter old = *this;
        ++(*this);
        return old;
    }

    int value() const { return value_; }

private:
    int value_;
};

int main()
{
    static_assert(std::is_same<decltype(++std::declval<Counter&>()), Counter&>::value,
                  "prefix returns a reference");
    static_assert(std::is_same<decltype(std::declval<Counter&>()++), Counter>::value,
                  "postfix returns a value");

    Counter counter{5};
    Counter& prefix = ++counter;
    assert(&prefix == &counter && counter.value() == 6);
    std::cout << "prefix = " << prefix.value() << ", counter = " << counter.value() << '\n';

    Counter postfix = counter++;
    assert(postfix.value() == 6 && counter.value() == 7);
    std::cout << "postfix = " << postfix.value() << ", counter = " << counter.value() << '\n';
    // prefix 引用同一个对象，因此后续自增也能通过它观察到。
    std::cout << "prefix now = " << prefix.value() << '\n';
}
