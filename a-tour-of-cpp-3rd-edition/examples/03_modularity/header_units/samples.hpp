/*
文件：examples/03_modularity/header_units/samples.hpp
示例：可重复包含的 Samples 公共头文件
作用：给 samples.cpp 和 user.cpp 提供 Samples 的成员声明及 root_sum 声明，函数体在 samples.cpp 中。
知识点：
  - 保护宏阻止同一翻译单元重复读取类定义，不解决不同文件间的重复函数定义。
  - 头文件自己包含 array 和 size_t 所需声明，不要求调用者事先包含其他头文件。
  - 调用者能看到成员类型和函数签名，const 下标只允许读元素。
背景与标准：
  对应《A Tour of C++》第三版 §3.2、§3.2.1；书内第 30—33 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低所需标准：C++11；头文件自给自足并防止同一翻译单元重复定义。
*/

// 保护宏只对同一翻译单元生效；其他翻译单元仍各包含自己的一份。
#ifndef TOUR_THIRD_SAMPLES_HPP
#define TOUR_THIRD_SAMPLES_HPP
#include <array>
#include <cstddef>

class Samples {
public:
    explicit Samples(std::array<double, 3> values);

    // 下标函数返回原元素的引用，越界抛出 out_of_range。
    double& operator[](std::size_t index);

    // const 版本只让调用者读元素；返回的引用不拥有元素，用引用时 Samples 必须还在。
    const double& operator[](std::size_t index) const;

    std::size_t size() const noexcept;

private:
    std::array<double, 3> values_;
};

// 读取原 Samples，不改样本，返回各元素的平方根之和。
double root_sum(const Samples& samples);
#endif
