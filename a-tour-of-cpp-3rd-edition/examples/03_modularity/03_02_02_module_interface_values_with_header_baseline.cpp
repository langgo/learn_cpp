/*
文件：examples/03_modularity/03_02_02_module_interface_values_with_header_baseline.cpp
示例：模块接口主题的单文件值类型基线
作用：在一个文件中比较三组样本并求平方根和；named_module 子目录另有真正导入和导出模块的版本。
知识点：
  - 此处只把类和运算放在同一个源文件，未定义命名模块。
  - operator== 通过公开下标逐项比较，不直接读取私有数组。
  - 比较函数只读两个原对象，返回一个独立的 bool 结果。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.2；书内第 33 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不使用模块导入的运行补充版本为 C++11。
*/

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

// 只读比较各对应元素，采用 double 的精确相等，不使用容差判定。
bool operator==(const Samples& left, const Samples& right) {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) {
        if (left[i] != right[i]) return false;
    }

    return true;
}

int main() {
    const Samples samples{{{4, 9, 16}}};
    const Samples same{{{4, 9, 16}}};

    // 每个 Samples 对象都有自己的数组；different 的取值不同，不会影响另外两个对象。
    const Samples different{{{4, 9, 25}}};

    assert(samples == same);
    assert(!(samples == different));

    double result = 0;
    for (std::size_t i = 0; i < samples.size(); ++i) result += std::sqrt(samples[i]);

    assert(std::abs(result - 9.0) < 1e-12);

    std::cout << "interface equal=" << std::boolalpha << (samples == same)
              << " root_sum=" << result << '\n';
}
