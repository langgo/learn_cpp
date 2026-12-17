/*
文件：examples/03_modularity/03_01_class_interfaces_and_out_of_class_definitions.cpp
示例：类内接口声明与类外成员定义
作用：先声明 RootSamples 的成员函数，再在类外实现它们，计算 4、9、16 的平方根之和。
知识点：
  - 类定义列出成员及其类型，成员函数体可以在类外用类名限定。
  - const 下标函数只让调用者读元素，返回的引用仍指向对象内部。
  - array 直接存放三个元素，at 会拒绝越界下标。
背景与标准：
  对应《A Tour of C++》第三版 §3.1；书内第 29 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// 类定义列出有哪些成员，函数声明说明怎样调用，函数体在类外给出具体实现。
class RootSamples {
public:
    explicit RootSamples(std::array<double, 3> samples);

    // 返回原元素的只读引用，调用者使用期间对象必须仍然存活；index 超出三项数组就抛出 out_of_range。
    const double& operator[](std::size_t index) const;

    std::size_t size() const noexcept;

private:
    std::array<double, 3> samples_;
};

// 类名限定把这个定义关联到 RootSamples，冒号后的列表直接给私有成员赋初值。
RootSamples::RootSamples(std::array<double, 3> samples) : samples_{samples} {}

const double& RootSamples::operator[](std::size_t index) const {
    return samples_.at(index);
}

std::size_t RootSamples::size() const noexcept { return samples_.size(); }

int main() {
    const RootSamples samples{{{4, 9, 16}}};
    double total = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) {
        total += std::sqrt(samples[i]); // <cmath> 提供声明，标准库提供实现。
    }

    assert(std::abs(total - 9.0) < 1e-12);

    std::cout << "samples=" << samples.size() << " root_sum=" << total << '\n';
}
