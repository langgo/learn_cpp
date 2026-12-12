// 对应《A Tour of C++》第三版 §3.2.2；书内第 33—35 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低所需标准：C++20；需要编译器的命名模块支持。
module;
#include <array>
#include <cstddef>
#include <ostream>
#include <vector>

export module tour_samples;

// 仅 export 的声明进入导出接口；依赖头文件留在全局模块片段。
export class Samples {
public:
    explicit Samples(std::array<double, 3> values) : values_{values} {}
    const double& operator[](std::size_t index) const { return values_.at(index); }
    std::size_t size() const noexcept { return values_.size(); }
private:
    std::array<double, 3> values_;
};

bool equal_elements(const Samples& left, const Samples& right) {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) if (left[i] != right[i]) return false;
    return true;
}
export bool operator==(const Samples& left, const Samples& right) {
    return equal_elements(left, right); // 帮助函数没有导出，用户不能直接按名字查找。
}

export template<class T>
void print_values(const std::vector<T>& values, std::ostream& output) {
    using namespace std; // 命名空间指令属于实现，不影响导入者的名字查找。
    output << '{';
    bool first = true;
    for (const T& value : values) {
        if (!first) output << ',';
        output << value;
        first = false;
    }
    output << "}\n";
}
