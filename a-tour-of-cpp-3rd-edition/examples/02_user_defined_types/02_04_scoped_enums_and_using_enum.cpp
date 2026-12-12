// 对应《A Tour of C++》第 3 版 §2.4，原书第 25–27 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；教学重点见本节文档。

#include <cassert>
import std;

enum class Color { red, blue, green };
enum class TrafficLight { green, yellow, red };

TrafficLight& operator++(TrafficLight& light)
{
    // using enum 仅引入项名，不把 TrafficLight 变为整数类型。
    using enum TrafficLight;
    switch (light) {
    case green: return light = yellow;
    case yellow: return light = red;
    case red: return light = green;
    }
    // 从底层整数构造的值可能没有对应枚举项，必须定义处理策略。
    throw std::invalid_argument{"unnamed traffic light"};
}

int main()
{
    const Color color{Color::red};
    const Color unnamed{5};
    auto signal = TrafficLight::red;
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
