// 对应《A Tour of C++》§11.5（Function Adaptors）；原书第 125 页。
// 重点：先使用绑定和成员适配，再与直接表达调用关系的 lambda 对照。

#include <cassert>
#include <functional>
#include <iostream>

int add_values(int left, int right)
{
    return left + right;
}

struct Counter {
    int value;
    int read() const { return value; }
};

int main()
{
    // bind 保存 2；_1 把调用实参传到原函数第二个位置。
    auto add_two = std::bind(add_values, 2, std::placeholders::_1);
    // mem_fn 将成员指针适配成 read(object) 调用。
    auto read = std::mem_fn(&Counter::read);
    // 适配器不拥有 counter，对象由局部变量保存。
    Counter counter{5};
    // lambda 直接写出相同的部分应用，不捕获外部状态。
    auto lambda = [](int value) { return add_values(2, value); };
    // 只比较返回值，不比较适配器与闭包的对象类型。
    assert(add_two(5) == 7 && lambda(5) == 7 && read(counter) == 5);
    std::cout << "bind=" << add_two(5) << '\n';
    std::cout << "mem_fn=" << read(counter) << '\n';
    std::cout << "lambda=" << lambda(5) << '\n';
}
