/*
文件：examples/03_modularity/03_02_01_header_interface_and_const_access.cpp
示例：头文件式类接口与 const 下标重载
作用：把可放进头文件的声明和实现放在一起演示，将最后一项改成 25，再通过只读接口求平方根和。
知识点：
  - 调用者靠声明使用函数，实现文件提供函数体，两边的签名必须一致。
  - 可写对象和 const 对象会选择不同的下标函数，返回的引用分别允许写和只允许读。
  - root_sum 用 const 引用读取原 Samples，不复制或修改输入对象。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.1；书内第 31 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 这些成员声明可放进头文件，内部 array 自己保存元素。
class Samples {
public:
    explicit Samples(std::array<double, 3> values);

    // 两个下标函数都检查范围并返回原元素的引用，对象销毁后引用不能再用。
    double& operator[](std::size_t index);

    const double& operator[](std::size_t index) const;

    std::size_t size() const noexcept;

private:
    std::array<double, 3> values_;
};

// 实现文件也包含同一个接口头文件，让编译器检查定义和声明是否一致。
Samples::Samples(std::array<double, 3> values) : values_{values} {}

double& Samples::operator[](std::size_t index) { return values_.at(index); }

const double& Samples::operator[](std::size_t index) const { return values_.at(index); }

std::size_t Samples::size() const noexcept { return values_.size(); }

// const 参数会选只读下标函数，元素仍放在调用者的原 Samples 中。
double root_sum(const Samples& samples) {
    double result = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) result += std::sqrt(samples[i]);
    return result;
}

int main() {
    Samples samples{{{4, 9, 16}}};
    samples[2] = 25; // 可写和只读访问使用不同重载。
    const double result = root_sum(samples);

    assert(std::abs(result - 10.0) < 1e-12);

    std::cout << "header root_sum=" << result << '\n';
}
