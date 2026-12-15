/*
文件：examples/05_classes/05_02_01_complex_arithmetic_and_const_members.cpp
示例：复数值类型、标量转换与算术运算符
作用：创建复数和由实数转换来的复数，算出和、差、积、商与相反数，再读取分量检查结果。
知识点：
  - 单参数构造函数没有 explicit，实数可以自动变成虚部为零的复数。
  - 复合赋值改当前对象，普通二元运算改左参数的副本并返回新值。
  - 乘除先算完实部和虚部再写回，除法发现零分母时抛出异常。
背景与标准：
  对应《A Tour of C++》第三版 §5.2.1；书内第 55 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Complex {
public:
    Complex(double real, double imag) : real_{real}, imag_{imag} {}

    // 不加 explicit 是为了让实数自动变成虚部为零的 Complex，参与混合运算。
    Complex(double real) : real_{real}, imag_{0} {}
    Complex() : real_{0}, imag_{0} {}

    double real() const noexcept { return real_; }
    double imag() const noexcept { return imag_; }
    void real(double value) noexcept { real_ = value; }
    void imag(double value) noexcept { imag_ = value; }

    // 修改当前复数后返回它自己的引用，可以继续使用这个对象。
    Complex& operator+=(Complex other) noexcept {
        real_ += other.real_; imag_ += other.imag_; return *this;
    }

    Complex& operator-=(Complex other) noexcept {
        real_ -= other.real_; imag_ -= other.imag_; return *this;
    }

    Complex& operator*=(Complex other) noexcept {
        // 先保存两个结果，避免更新实部后破坏虚部计算。
        const double real = real_ * other.real_ - imag_ * other.imag_;
        const double imag = real_ * other.imag_ + imag_ * other.real_;
        real_ = real; imag_ = imag; return *this;
    }

    // 计算得到的分母为零时抛出 domain_error，当前对象保持原值。
    Complex& operator/=(Complex other) {
        const double denominator = other.real_ * other.real_ + other.imag_ * other.imag_;

        // 在计算并写回两个新分量之前先检查分母。
        if (denominator == 0) { throw std::domain_error{"zero divisor"}; }
        const double real = (real_ * other.real_ + imag_ * other.imag_) / denominator;
        const double imag = (imag_ * other.real_ - real_ * other.imag_) / denominator;
        real_ = real; imag_ = imag; return *this;
    }

private:
    double real_;
    double imag_;
};

// 这几个运算通过公开成员完成，左边和右边都允许从实数转换成 Complex。
// left 是副本，+= 改这个副本，外层按值返回结果，不改原输入。
Complex operator+(Complex left, Complex right) { return left += right; }

Complex operator-(Complex left, Complex right) { return left -= right; }

Complex operator*(Complex left, Complex right) { return left *= right; }

Complex operator/(Complex left, Complex right) { return left /= right; }

Complex operator-(Complex value) { return {-value.real(), -value.imag()}; }

// 比较两个分量的精确相等，不作为浮点近似相等判定。
bool operator==(Complex left, Complex right) {
    return left.real() == right.real() && left.imag() == right.imag();
}

bool operator!=(Complex left, Complex right) { return !(left == right); }

int main() {
    const Complex a{1, 2};
    Complex b = 3; // 本算术类型有意允许标量转换。
    const auto sum = a + b;
    const auto product = a * b;
    const auto quotient = product / b;
    const auto difference = b - a;
    const auto negative = -a;

    assert(std::abs(quotient.real() - a.real()) < 1e-10);
    assert(std::abs(quotient.imag() - a.imag()) < 1e-10);
    assert(sum != a && !(sum == a));

    b.real(4); b.imag(1);

    std::cout << "sum=" << sum.real() << ',' << sum.imag() << '\n';
    std::cout << "product=" << product.real() << ',' << product.imag() << '\n';
    std::cout << "difference=" << difference.real() << ',' << difference.imag() << '\n';
    std::cout << "negative=" << negative.real() << ',' << negative.imag() << '\n';
}
