/*
文件：examples/03_modularity/named_module/tour_samples.cppm
示例：Samples 命名模块接口与非导出实现细节
作用：把 Samples、相等运算和打印模板导出给 user.cpp，逐项比较的帮助函数留在模块内。
知识点：
  - module; 后先包含传统头文件，随后声明命名模块，二者的声明归属不同。
  - export 让导入者能按名字使用接口，未导出的帮助函数不能这样直接使用。
  - 导入者可用模板定义生成具体类型的打印函数，函数中的 using 不改变导入者的查找范围。
背景与标准：
  对应《A Tour of C++》第三版 §3.2.2；书内第 33—35 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低所需标准：C++20；需要编译器的命名模块支持。
*/

// 这里先按传统方式处理头文件，它们的声明不属于后面定义的 tour_samples 模块。
module;
#include <array>
#include <cstddef>
#include <ostream>
#include <vector>

export module tour_samples;

// export 让导入者能直接使用 Samples；依赖头文件放在前面的全局模块片段。
export class Samples {
public:
    explicit Samples(std::array<double, 3> values) : values_{values} {}

    const double& operator[](std::size_t index) const { return values_.at(index); }

    std::size_t size() const noexcept { return values_.size(); }

private:
    std::array<double, 3> values_;
};

// 这个函数只供模块内部比较元素，未导出，调用者不能直接写它的名字来调用。
bool equal_elements(const Samples& left, const Samples& right) {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) if (left[i] != right[i]) return false;
    return true;
}

export bool operator==(const Samples& left, const Samples& right) {
    return equal_elements(left, right);
}

// 读取原 values 并写入 output；T 要能用于流的 <<，输出抛异常时交给调用者。
// 导入者要根据这段模板定义生成对应 T 的打印函数。
export template<class T>
void print_values(const std::vector<T>& values, std::ostream& output) {
    using namespace std; // 这个 using 只影响函数内部，不让导入者自动获得 std 名字。

    output << '{';

    bool first = true;
    for (const T& value : values) {
        if (!first) output << ',';
        output << value;
        first = false;
    }

    output << "}\n";
}
