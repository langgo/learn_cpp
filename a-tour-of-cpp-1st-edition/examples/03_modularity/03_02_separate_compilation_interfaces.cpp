// 对应《A Tour of C++》§3.2，分离编译；原书第 24 页。
// 来源说明：文件边界对照：采用标准容器与只读接口；原书 Vector.h/user.cpp 片段见文档。
// 单文件展示声明与定义分离；实际多翻译单元版本见 multi_translation_unit_vector 子目录。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

// 真实项目可把完整类定义放入头文件，让两个翻译单元共享同一接口和布局。
class Vector {
public:
    explicit Vector(std::size_t size);
    // 非 const 对象返回可修改引用；const 重载返回值，保证只读调用不修改对象。
    double& operator[](std::size_t index);
    double operator[](std::size_t index) const;
    std::size_t size() const;
private:
    std::vector<double> elements_;
};

// 声明足以让调用者编译调用；最终链接必须找到对应定义。
// const 引用借用容器，不复制数据，也不转移所有权。
double sqrt_sum(const Vector& values);

// 以下定义在实际项目中可以放入另一个翻译单元。
// 同一文件中的声明和定义还不构成分离编译；实现文件也应包含接口头文件以核对类型。
Vector::Vector(std::size_t size) : elements_(size) {}
double& Vector::operator[](std::size_t index) { return elements_.at(index); }
double Vector::operator[](std::size_t index) const { return elements_.at(index); }
std::size_t Vector::size() const { return elements_.size(); }

// 算法依赖 size 和下标接口；输入元素应适合实数平方根运算。
double sqrt_sum(const Vector& values) {
    double sum = 0;
    // 只访问 [0, size())；size 本身是尾后位置，不是有效下标。
    for (std::size_t index = 0; index != values.size(); ++index) {
        sum += std::sqrt(values[index]);
    }
    return sum;
}

int main() {
    Vector values(2);
    values[0] = 4;
    values[1] = 9;
    const double result = sqrt_sum(values);
    // 此结果与真实两翻译单元程序一致；计算行为不应因文件拆分改变。
    assert(std::abs(result - 5) < 1e-10);
    std::cout << "sqrt_sum=" << result << '\n';
}
