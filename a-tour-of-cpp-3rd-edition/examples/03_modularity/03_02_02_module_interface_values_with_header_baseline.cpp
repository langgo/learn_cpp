// 对应《A Tour of C++》第三版 §3.2.2；书内第 33 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

// 这个接口示例可单独运行；named_module 子目录中提供真正使用 export/import 的版本。
class Samples {
public:
    explicit Samples(std::array<double, 3> values) : values_{values} {}
    const double& operator[](std::size_t index) const { return values_.at(index); }
    std::size_t size() const noexcept { return values_.size(); }
private:
    std::array<double, 3> values_;
};

bool operator==(const Samples& left, const Samples& right) {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) {
        if (left[i] != right[i]) return false; // 这里定义逐元素精确相等语义。
    }
    return true;
}

int main() {
    const Samples samples{{{4, 9, 16}}};
    const Samples same{{{4, 9, 16}}};
    const Samples different{{{4, 9, 25}}};
    assert(samples == same);
    assert(!(samples == different));
    double result = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) result += std::sqrt(samples[i]);
    assert(std::abs(result - 9.0) < 1e-12);
    std::cout << "interface equal=" << std::boolalpha << (samples == same)
              << " root_sum=" << result << '\n';
}
