// 对应《A Tour of C++》§2.5，原书第 20–21 页。
// 来源说明：原例补全：保留枚举和红绿黄转换，增加未列出值的异常路径与验证。
// 教学重点：作用域枚举防止类型混用；自定义递增表达状态转换，对照普通枚举。

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>

// enum class 的枚举项在各自类型作用域内，两个类型的 red 不冲突。
enum class Color { red, blue, green };
enum class TrafficLight { green, yellow, red };

// 枚举不自动提供算术递增；此重载把前缀 ++ 定义成绿、黄、红之间的状态转换。
// 非常量引用修改原状态，并返回同一个对象的引用以保留前缀递增语义。
TrafficLight& operator++(TrafficLight& light)
{
    switch (light) {
    case TrafficLight::green:
        // 赋值先更新 light，赋值表达式再产生引用作为返回值，调用者拿到的是新状态。
        return light = TrafficLight::yellow;
    case TrafficLight::yellow:
        return light = TrafficLight::red;
    case TrafficLight::red:
        return light = TrafficLight::green;
    }
    // 显式转换可以产生未列出的值；用异常处理其他值，避免非 void 函数执行到末尾。
    throw std::invalid_argument{"unknown traffic light"};
}

// 小型枚举按值传参；返回字符串字面量的观察指针，不要求调用者释放文字。
const char* name(TrafficLight light)
{
    switch (light) {
    case TrafficLight::green:
        return "green";
    case TrafficLight::yellow:
        return "yellow";
    case TrafficLight::red:
        return "red";
    }
    throw std::invalid_argument{"unknown traffic light"};
}

namespace legacy {
// 旧式枚举项进入 legacy 作用域且可隐式转为整数；未指定值时从 0 依次递增。
enum Color { red, green, blue };
}

int main()
{
    // 编译期核对 Color 不隐式转换为 int；这种类型限制防止颜色常量与普通整数误混。
    static_assert(!std::is_convertible<Color, int>::value, "scoped enum stays typed");
    const Color color{Color::red};
    TrafficLight light{TrafficLight::red};
    // ++light 更新原变量，再按值复制当前枚举状态给 next。
    const TrafficLight next{++light};
    // 核对交通灯从红变绿，独立的颜色值仍是 Color::red，二者属于不同类型。
    assert(next == TrafficLight::green && color == Color::red);
    std::cout << "next = " << name(next) << '\n';
    const int old_color{legacy::green};
    std::cout << "plain enum green = " << old_color << '\n';
    // 作用域枚举转换为整数需要显式表达意图；打印底层值并不改变枚举的类型。
    std::cout << "explicit red value = " << static_cast<int>(Color::red) << '\n';
    try {
        // 固定底层类型允许这个可表示的非枚举项值；随后 ++ 应走异常路径，而不是走到函数末尾。
        light = static_cast<TrafficLight>(99);
        ++light;
        return 1;
    } catch (const std::invalid_argument&) {
        std::cout << "unknown value rejected\n";
    }
}
