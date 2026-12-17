/*
文件：examples/17_numerics/17_10_range_checks_and_library_computation.cpp
示例：选择够宽的整数求和，再计算复数到原点的距离
作用：累加三个 100 得到 300，检查所选整数类型的范围，再用复数库计算位移 (3,4) 的模长。
知识点：
  - 用整数别名选择足够宽的类型，再用 static_assert 检查本例所需的范围。
  - 从 Total{0} 开始，accumulate 的中间结果也保存在 Total 中。
  - 用复数库计算到原点的距离；整数检查相等，浮点数则检查误差是否足够小。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §17.10；书页 235。
  重点：检查计算范围并使用标准数值函数，浮点允许误差要单独确定。
*/

#include <cassert>

import std;

int main()
{
    // 选择足够宽的整数类型，还要确认本例每一步计算结果都放得下。
    using Total = std::int_least64_t;

    static_assert(std::numeric_limits<Total>::max() >= 300, "sum range required");

    const std::vector<Total> samples{100, 100, 100};

    // Total{0} 让累加保持宽整数；若改为 int 的 0，累加器不会因为输入元素较宽而自动变宽。
    const Total total = std::accumulate(samples.begin(), samples.end(), Total{0});

    // 模长由标准复数库计算，不自己展开实部、虚部的运算。
    const std::complex<double> displacement{3.0, 4.0};
    const double length = std::abs(displacement);

    // 本例每一步整数相加都不溢出，可以直接检查相等；浮点距离则检查允许误差。
    assert(total == 300 && std::abs(length - 5.0) < 1e-12);

    std::cout << "total=" << total << " magnitude=" << length << '\n';
}
