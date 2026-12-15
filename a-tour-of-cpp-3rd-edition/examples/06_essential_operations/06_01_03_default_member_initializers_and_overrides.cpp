/*
文件：examples/06_essential_operations/06_01_03_default_member_initializers_and_overrides.cpp
示例：默认成员初值与构造函数覆盖
作用：构造零值、仅实部及实虚部都有值的 Complex，比较各构造路径的成员结果。
知识点：
  - 构造函数没有给成员写初值时，就使用成员声明处的 0。
  - 构造函数另外写了成员初值，就用这个值，不用声明处的默认值。
  - 不传构造参数时，成员也会使用声明处写好的初值。
背景与标准：
  对应《A Tour of C++》第三版 §6.1.3；书内第 74 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Complex {
public:
    Complex() = default;

    // 这个构造函数只设置 real_；imag_ 继续使用声明处的 0，不必重复写一遍。
    Complex(double real) : real_{real} {}
    Complex(double real, double imag) : real_{real}, imag_{imag} {}

    double real() const noexcept { return real_; }
    double imag() const noexcept { return imag_; }

private:
    double real_ = 0;
    double imag_ = 0; // 构造函数未显式初始化该成员时，采用这个初值。
};

int main() {
    // 没有传构造参数；两个成员仍是零，因为成员声明写了初值，不是因为局部变量会自动清零。
    const Complex zero;
    const Complex real{3};
    const Complex pair{3, 4};

    assert(std::abs(zero.real()) < 1e-10 && std::abs(real.imag()) < 1e-10);

    std::cout << "default=" << zero.real() << ',' << zero.imag() << '\n';
    std::cout << "single=" << real.real() << ',' << real.imag() << '\n';
    std::cout << "pair=" << pair.real() << ',' << pair.imag() << '\n';
}
