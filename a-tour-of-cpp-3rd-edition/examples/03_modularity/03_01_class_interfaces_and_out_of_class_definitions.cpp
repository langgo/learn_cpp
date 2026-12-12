// 对应《A Tour of C++》第三版 §3.1；书内第 29 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

// 类定义给出布局；函数声明给出接口，后续定义再提供函数体。
class RootSamples {
public:
    explicit RootSamples(std::array<double, 3> samples);
    const double& operator[](std::size_t index) const;
    std::size_t size() const noexcept;
private:
    std::array<double, 3> samples_;
};

RootSamples::RootSamples(std::array<double, 3> samples) : samples_{samples} {}
const double& RootSamples::operator[](std::size_t index) const {
    return samples_.at(index); // const 接口允许通过只读对象调用。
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
