// 对应《A Tour of C++》§11.4（Time）；原书第 125 页。
// 重点：区分时间点、时间间隔、单位转换和实际性能测量。

#include <cassert>
#include <chrono>
#include <iostream>

int main()
{
    // steady_clock 单调；此处构造时间点，不测量实际耗时。
    using Clock = std::chrono::steady_clock;
    using Milliseconds = std::chrono::milliseconds;
    // 显式选择毫秒刻度，不依赖时钟的原生周期；零点不代表日历日期。
    using TimePoint = std::chrono::time_point<Clock, Milliseconds>;
    const TimePoint start{};
    // 有单位的 duration 可加到时间点。
    const TimePoint finish = start + Milliseconds{1500};
    // 同一时钟的时间点相减，得到有单位的 duration。
    const auto elapsed = finish - start;
    // duration_cast 转换单位，count 取出该单位下的计数。
    const auto milliseconds = std::chrono::duration_cast<Milliseconds>(elapsed);
    // 整数秒截去余量，1500 毫秒得到 1 秒。
    const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(elapsed);
    // 检查固定单位转换，不对实际耗时作断言。
    assert(milliseconds.count() == 1500 && seconds.count() == 1);
    std::cout << milliseconds.count() << " ms\n";
    std::cout << seconds.count() << " s\n";
}
