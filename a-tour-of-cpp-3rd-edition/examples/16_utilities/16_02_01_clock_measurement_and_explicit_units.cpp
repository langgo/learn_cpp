/*
文件：examples/16_utilities/16_02_01_clock_measurement_and_explicit_units.cpp
示例：用单调时钟测量求和并显式换算时长
作用：计算一千个 1 的总和，打印本次测得的纳秒间隔，并比较 10 毫秒加 33 微秒的完整与截断值。
知识点：
  - steady_clock 不会因为系统校准日期时间而倒退，适合测量耗时。
  - 记录同一时钟的开始和结束时刻，相减得到带单位的耗时 duration。
  - 整数 duration_cast 会向零截断；输出纳秒数不代表时钟真的能分辨一纳秒。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.2.1（Clocks）；书页 214。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

int main()
{
    using namespace std::chrono;
    using namespace std::chrono_literals;
    std::vector<int> values(1000, 1);
    const auto first = steady_clock::now(); // 单调时钟适合测量间隔。
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    const auto finish = steady_clock::now();

    // 换成纳秒只改变输出单位，不会提高时钟精度；短任务可能测得零，每次结果也可能不同。
    const auto elapsed = duration_cast<nanoseconds>(finish - first);

    assert(sum == 1000); // 不断言执行耗时或时钟分辨率。

    std::cout << "sum=" << sum << " measurement=" << elapsed.count() << "ns\n";

    // 毫秒加微秒时，结果使用能保留微秒的类型，因此不会丢掉额外的 33 微秒。
    const auto interval = 10ms + 33us;

    assert(duration_cast<microseconds>(interval).count() == 10033);

    std::cout << "requested=" << interval << " truncated="
              << duration_cast<milliseconds>(interval) << '\n';
}
