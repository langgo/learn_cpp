// 对应《A Tour of C++》§3.1，引言；原书第 23 页。
// 来源说明：存储对照：使用标准 vector、检查访问与常量查询；原书 elem/sz 类外定义见文档。
// 把接口声明和成员定义分开；具体类的私有表示仍是类定义的一部分。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

// 使用者根据这些声明调用成员函数，不必在此处看到函数体。
class Vector {
public:
    // explicit 防止整数意外隐式转换为 Vector；本例约定大小非负。
    explicit Vector(int size);
    double& operator[](int index);
    int size() const;
private:
    // 私有成员禁止外部直接访问，但编译器仍能看到布局；成员容器自动管理内存。
    std::vector<double> elements_;
};

// 类名限定符把类外定义关联到先前声明；成员在进入构造函数体前初始化。
// static_cast 只转换类型，不检查负数；本例调用方传入可表示的非负大小。
Vector::Vector(int size) : elements_(static_cast<std::size_t>(size)) {}
double& Vector::operator[](int index) {
    // 返回元素引用，使 values[index] 可以作为赋值目标；at 检查有效范围，失败时抛出异常。
    return elements_.at(static_cast<std::size_t>(index));
}
int Vector::size() const { return static_cast<int>(elements_.size()); }

int main() {
    Vector values(2);
    values[0] = 4;
    values[1] = 9;
    // 标准库 sqrt 的接口来自 <cmath>，实现由库提供；本例输入满足非负实数的要求。
    const double result = std::sqrt(values[0]) + std::sqrt(values[1]);
    // 核对平方根之和，用误差范围而非浮点精确相等。
    assert(std::abs(result - 5) < 1e-10);
    std::cout << "size=" << values.size() << ", sqrt_sum=" << result << '\n';
}
