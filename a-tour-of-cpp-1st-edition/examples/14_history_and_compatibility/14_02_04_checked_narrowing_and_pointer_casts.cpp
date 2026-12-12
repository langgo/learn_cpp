// 对应《A Tour of C++》§14.2.4（Casts）；原书第 161 页。
// 具名转换必须满足对象与范围前提；越界演示先检查源类型的值位数。

#include <cassert>
#include <iostream>
#include <limits>
#include <stdexcept>

int narrow_integer(long long value)
{
    // 转换前与 int 的上下界比较；已超范围就抛异常，而不是先窄化再观察丢失的信息。
    if (value < std::numeric_limits<int>::min()
        || value > std::numeric_limits<int>::max())
        throw std::range_error{"integer out of range"};
    // 只有范围检查通过才执行静态转换；普通 static_cast 本身不提供这种抛异常的检查。
    return static_cast<int>(value);
}

struct Widget { int value; };

int main()
{
    Widget widget{7};
    // void* 暂时丢失静态类型，不改变 widget 对象的类型、地址或生命周期，也不获得所有权。
    void* erased = &widget;
    // 恢复正确类型的前提是 erased 确实来自仍存活的 Widget；转换不会动态检查这个前提。
    Widget* recovered = static_cast<Widget*>(erased);
    const int narrowed = narrow_integer(42);
    assert(recovered == &widget && narrowed == 42);
    std::cout << "value=" << recovered->value << " narrow=" << narrowed << '\n';
    // digits 是不含符号位的值位数，标准允许 int 与 long long 同宽，不能假定 int 是 32 位。
    if (std::numeric_limits<long long>::digits > std::numeric_limits<int>::digits) {
        // 先确认源类型更宽，再构造 int 范围外、long long 范围内的值。
        long long outside = std::numeric_limits<int>::min();
        // 先确认 long long 更宽，递减才仍处于源类型范围内，同时落到 int 最小值以下。
        --outside;
        try {
            narrow_integer(outside);
            // 如果本应超范围的转换没有抛异常，用非零退出标记验证失败。
            return 1;
        } catch (const std::range_error& error) {
            std::cout << error.what() << '\n';
        }
    } else {
        // 等宽平台没有这里需要的更宽整数输入，跳过失败演示而不是构造有符号溢出。
        std::cout << "no wider source type; failure demo skipped\n";
    }
}
