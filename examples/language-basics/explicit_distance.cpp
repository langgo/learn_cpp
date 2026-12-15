// 教学补充：对比 explicit 对构造函数隐式转换的影响。
// 最低标准：C++11；默认按 C++23 验证。

#include <iostream>
#include <type_traits>

class ImplicitDistance {
public:
    constexpr ImplicitDistance(int metres) : metres_{metres} {}
    constexpr int metres() const { return metres_; }

private:
    int metres_;
};

class Distance {
public:
    explicit constexpr Distance(int metres) : metres_{metres} {}
    constexpr int metres() const { return metres_; }

private:
    int metres_;
};

void print_implicit(ImplicitDistance distance)
{
    std::cout << "implicit argument = " << distance.metres() << " m\n";
}

void print_explicit(Distance distance)
{
    std::cout << "explicit argument = " << distance.metres() << " m\n";
}

int main()
{
    ImplicitDistance a = 10;
    ImplicitDistance b = {20};
    Distance c{10};
    Distance d(20);
    std::cout << "implicit objects = " << a.metres() << ' ' << b.metres() << '\n';
    std::cout << "explicit objects = " << c.metres() << ' ' << d.metres() << '\n';

    print_implicit(30);             // 编译器把 int 隐式转换为 ImplicitDistance。
    print_explicit(Distance{30});   // 调用方明确构造 Distance，再传递对象。

    static_assert(std::is_convertible<int, ImplicitDistance>::value, "implicit conversion allowed");
    static_assert(!std::is_convertible<int, Distance>::value, "implicit conversion rejected");
    constexpr Distance unit{1};
    static_assert(unit.metres() == 1, "explicit and constexpr are independent");

    // 编译错误：复制初始化不能通过 explicit 构造函数把 int 转成 Distance。
    // Distance invalid = 10;
    // 编译错误：复制列表初始化最终选中了 explicit 构造函数。
    // Distance invalid_list = {10};
    // 编译错误：函数传参不能隐式把 int 转成 Distance。
    // print_explicit(30);
}
