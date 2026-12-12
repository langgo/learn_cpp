// 对应《A Tour of C++》第三版 §3.2.1；书内第 31 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

// 这部分可放入头文件；标准库成员自动管理存储。
class Samples {
public:
    explicit Samples(std::array<double, 3> values);
    double& operator[](std::size_t index);
    const double& operator[](std::size_t index) const;
    std::size_t size() const noexcept;
private:
    std::array<double, 3> values_;
};

// 实现文件也应包含接口头文件，使编译器核对定义。
Samples::Samples(std::array<double, 3> values) : values_{values} {}
double& Samples::operator[](std::size_t index) { return values_.at(index); }
const double& Samples::operator[](std::size_t index) const { return values_.at(index); }
std::size_t Samples::size() const noexcept { return values_.size(); }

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
