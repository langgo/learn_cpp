// 对应《A Tour of C++》第三版 §3.2.1；书内第 31—33 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++11；与用户翻译单元共享同一接口声明。
#include "samples.hpp"
#include <cmath>

Samples::Samples(std::array<double, 3> values) : values_{values} {}
double& Samples::operator[](std::size_t index) { return values_.at(index); }
const double& Samples::operator[](std::size_t index) const { return values_.at(index); }
std::size_t Samples::size() const noexcept { return values_.size(); }

double root_sum(const Samples& samples) {
    double result = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) result += std::sqrt(samples[i]);
    return result;
}
