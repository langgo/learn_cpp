// 对应《A Tour of C++》§4.6，复制与移动；原书第 48 页。
// 来源说明：原例补全：保留复数逐成员构造与赋值，增加修改原对象后的独立性验证。
// 具体复数值类型可使用默认逐成员复制，区分初始化新对象与给已有对象赋值。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <iostream>

class Complex {
public:
    // 默认实参让这个构造函数也可无参调用，并初始化两个分量，避免未初始化状态。
    Complex(double real = 0, double imaginary = 0) : real_{real}, imaginary_{imaginary} {}
    double real() const noexcept { return real_; }
    double imaginary() const noexcept { return imaginary_; }
    void real(double value) noexcept { real_ = value; }
private:
    // 表示只有两个数值成员，不拥有外部资源，默认复制各成员符合独立值语义。
    double real_;
    double imaginary_;
};

int main() {
    Complex original{1, 2};
    // 从已有对象初始化新对象，使用隐式复制构造函数，不是复制赋值。
    Complex initialized{original};
    // 先默认构造一个已有对象；后续 assigned = initialized 调用复制赋值运算符。
    Complex assigned;
    assigned = initialized;
    // 只修改原对象的成员；副本已经存有自己的分量，不借用原对象存储。
    original.real(9);
    // 验证副本值保持原来的实部；用误差界，不用浮点精确相等做断言。
    assert(std::abs(initialized.real() - 1) < 1e-10);
    assert(std::abs(assigned.imaginary() - 2) < 1e-10);
    std::cout << "original=" << original.real() << ',' << original.imaginary() << '\n';
    std::cout << "initialized=" << initialized.real() << ',' << initialized.imaginary() << '\n';
    std::cout << "assigned=" << assigned.real() << ',' << assigned.imaginary() << '\n';
}
