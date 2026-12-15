/*
文件：examples/03_modularity/header_units/samples.cpp
示例：头文件接口对应的独立实现翻译单元
作用：实现 samples.hpp 中声明的 Samples 成员和 root_sum，和同目录 user.cpp 一起链接成程序。
知识点：
  - 实现文件包含同一头文件，编译器能检查定义是否与声明匹配。
  - 两个下标函数分别允许写和只允许读，array::at 检查下标范围。
  - 这里没有 main，必须与调用端一起构建，不能独立作为程序入口。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.1；书内第 31—33 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低所需标准：C++11；与用户翻译单元共享同一接口声明。
*/

#include "samples.hpp"
#include <cmath>

// 这里包含同一接口头文件，定义与声明不一致时编译器会报错。
Samples::Samples(std::array<double, 3> values) : values_{values} {}

double& Samples::operator[](std::size_t index) { return values_.at(index); }

const double& Samples::operator[](std::size_t index) const { return values_.at(index); }

std::size_t Samples::size() const noexcept { return values_.size(); }

// const 参数选只读下标函数，数组仍放在调用者的 Samples 里。
double root_sum(const Samples& samples) {
    double result = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) {
      result += std::sqrt(samples[i]);
    }
    return result;
}
