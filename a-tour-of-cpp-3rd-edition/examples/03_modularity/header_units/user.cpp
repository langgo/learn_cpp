// 对应《A Tour of C++》第三版 §3.2.1；书内第 31—33 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++11；用户只包含接口，不包含实现源文件。
#include "samples.hpp"
#include "samples.hpp" // 重复包含由 include guard 处理。
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    Samples samples{{{4, 9, 16}}};
    samples[2] = 25;
    const double result = root_sum(samples);
    assert(std::abs(result - 10.0) < 1e-12);
    std::cout << "separate root_sum=" << result << '\n';
}
