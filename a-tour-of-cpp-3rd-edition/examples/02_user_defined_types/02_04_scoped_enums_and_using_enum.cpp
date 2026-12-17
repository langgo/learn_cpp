/*
文件：examples/02_user_defined_types/02_04_scoped_enums_and_using_enum.cpp
示例：作用域枚举、循环状态转换与未命名值
作用：让交通灯按红、绿、黄循环切换，比较两类枚举的整数转换，并拒绝没有项名的交通灯值。
知识点：
  - enum class 的项名属于自己的类型，不能自动变成整数。
  - using enum 让当前函数可以直接写项名，switch 决定下一个状态。
  - 枚举可以含没有项名的值；语言允许创建它，不代表交通灯操作接受它。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.4，原书第 25–27 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；教学重点见本节文档。
*/

#include <cassert>

import std;

enum class Color { red, blue, green };

enum class TrafficLight { green, yellow, red };

// 改成下一个交通灯状态并返回原变量的引用；没有对应项名时抛出异常，变量不变。
TrafficLight& operator++(TrafficLight& light)
{
    // using enum 让这里能直接写 green 等项名，TrafficLight 仍不能自动转成整数。
    using enum TrafficLight;
    switch (light) {
    case green: return light = yellow;
    case yellow: return light = red;
    case red: return light = green;
    }

    // 用整数可以构造出没有项名的枚举值，这里选择抛出异常来拒绝它。
    throw std::invalid_argument{"unnamed traffic light"};
}

int main()
{
    const Color color{Color::red};

    // 直接用花括号，以可接受范围内的整数初始化；5 没有项名，但语言允许保存这个值。
    const Color unnamed{5};
    auto signal = TrafficLight::red;

    // ++signal 先改 signal 再返回它的引用，这里把改后的值复制给 next。
    const TrafficLight next{++signal};

    assert(next == TrafficLight::green && signal == next);

    enum PlainColor { red, green, blue };
    const int old_style{green};

    std::cout << "scoped red = " << static_cast<int>(color)
              << ", unnamed = " << static_cast<int>(unnamed) << '\n';
    std::cout << "next light = " << static_cast<int>(next)
              << ", plain green = " << old_style << '\n';

    auto invalid = TrafficLight{9};
    try {
        ++invalid;
        return 1;
    } catch (const std::invalid_argument&) {
        std::cout << "unnamed light rejected\n";
    }
}
