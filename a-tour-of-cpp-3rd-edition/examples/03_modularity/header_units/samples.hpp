// 对应《A Tour of C++》第三版 §3.2、§3.2.1；书内第 30—33 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++11；头文件自给自足并防止同一翻译单元重复定义。
#ifndef TOUR_THIRD_SAMPLES_HPP
#define TOUR_THIRD_SAMPLES_HPP
#include <array>
#include <cstddef>

class Samples {
public:
    explicit Samples(std::array<double, 3> values);
    double& operator[](std::size_t index);
    const double& operator[](std::size_t index) const;
    std::size_t size() const noexcept;
private:
    std::array<double, 3> values_;
};
double root_sum(const Samples& samples);
#endif
