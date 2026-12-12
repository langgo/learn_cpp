// 对应《A Tour of C++》§11.5.3（function）；原书第 127 页。
// 重点：以固定调用签名存储不同可调用对象，区分策略状态、转换和输出空间。

#include <algorithm>
#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <vector>

enum class RoundStyle { truncate, nearest };

struct Round {
    // 策略是函数对象自身的状态。
    RoundStyle style;
    int operator()(double value) const
    {
        // round 半值远离零；直接转换向零截断。结果须能由 int 表示。
        return static_cast<int>(style == RoundStyle::nearest ? std::round(value) : value);
    }
};

int round_value(double value)
{
    return static_cast<int>(std::round(value));
}

int twice(int value)
{
    return value * 2;
}

int main()
{
    // 固定 int(double) 接口可保存不同类型的兼容目标。
    std::function<int(double)> operation = round_value;
    // 输入及舍入结果均在 int 范围内，检查整数结果。
    assert(operation(7.6) == 8);
    std::cout << operation(7.6) << '\n';
    // 赋值替换目标，保存新的策略对象。
    operation = Round{RoundStyle::truncate};
    std::cout << operation(7.6) << '\n';
    RoundStyle style = RoundStyle::nearest;
    // 按值捕获策略，不依赖外部变量的后续值或寿命。
    operation = [style](double value) { return Round{style}(value); };
    std::cout << operation(7.6) << '\n';
    const std::vector<double> input{7.6};
    // transform 写入已有元素，先创建足够的输出空间。
    std::vector<int> output(input.size());
    // 逐项调用 operation，把 int 结果写入输出范围。
    std::transform(input.begin(), input.end(), output.begin(), operation);
    assert(output.front() == 8);
    std::cout << output.front() << '\n';
    // double 实参可转换，int(int) 能适配 int(double)。
    // 3.9 先截断为 3，再执行 twice 得到 6。
    operation = twice;
    assert(operation(3.9) == 6);
    std::cout << "converted=" << operation(3.9) << '\n';
}
