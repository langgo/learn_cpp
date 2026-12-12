// 对应《A Tour of C++》§4.2.1，算术类型；原书第 35 页。
// 来源说明：原例补全：保留复数接口和 f 的原始运算数据，乘除算法与集中输出为补充。
// 把复数实现为具体算术类型：成员复合赋值与非成员对称运算配合。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

class Complex {
public:
    // 默认构造初始化两个分量为零，避免未初始化的数值状态。
    Complex() : real_{0}, imaginary_{0} {}
    // 允许从实数隐式转为复数，使 2 * left 这类混合算术符合通常含义。
    Complex(double real) : real_{real}, imaginary_{0} {}
    Complex(double real, double imaginary) : real_{real}, imaginary_{imaginary} {}
    // const 读取适用于只读复数；类内定义隐式 inline，但不强制机器码展开调用。
    double real() const noexcept { return real_; }
    double imaginary() const noexcept { return imaginary_; }
    void real(double value) noexcept { real_ = value; }
    void imaginary(double value) noexcept { imaginary_ = value; }
    // 复合赋值需要访问内部表示，作为成员；返回当前对象引用，支持常规运算符使用。
    Complex& operator+=(Complex other) noexcept {
        real_ += other.real_; imaginary_ += other.imaginary_; return *this;
    }
    Complex& operator-=(Complex other) noexcept {
        real_ -= other.real_; imaginary_ -= other.imaginary_; return *this;
    }
    Complex& operator*=(Complex other) noexcept {
        // 先保存新实部，计算新虚部时仍使用旧的两个分量，避免更新顺序破坏公式。
        const double next_real = real_ * other.real_ - imaginary_ * other.imaginary_;
        imaginary_ = real_ * other.imaginary_ + imaginary_ * other.real_;
        real_ = next_real;
        return *this;
    }
    Complex& operator/=(Complex other) {
        // 按复数除法公式计算模的平方；教学实现适用于这些小数值，未覆盖数值极限处理。
        const double denominator = other.real_ * other.real_ + other.imaginary_ * other.imaginary_;
        // 先检查分母再修改对象；失败时被除对象保持原值，不能声明为 noexcept。
        if (denominator == 0) { throw std::domain_error{"zero complex divisor"}; }
        const double next_real = (real_ * other.real_ + imaginary_ * other.imaginary_) / denominator;
        imaginary_ = (imaginary_ * other.real_ - real_ * other.imaginary_) / denominator;
        real_ = next_real;
        return *this;
    }
private:
    double real_;
    double imaginary_;
};

// 非成员对称运算允许两侧使用同样的隐式转换；按值传入的 left 是副本，修改它不影响调用者。
Complex operator+(Complex left, Complex right) { return left += right; }
Complex operator-(Complex left, Complex right) { return left -= right; }
Complex operator*(Complex left, Complex right) { return left *= right; }
Complex operator/(Complex left, Complex right) { return left /= right; }
// 一元负号只依赖公开读取接口，因此不需要成为成员或友元。
Complex operator-(Complex value) { return {-value.real(), -value.imaginary()}; }
bool operator==(Complex left, Complex right) {
    // 相等运算保留两个分量的精确比较语义；数值计算的近似验证另用误差范围。
    return left.real() == right.real() && left.imaginary() == right.imaginary();
}
bool operator!=(Complex left, Complex right) { return !(left == right); }

void print(const char* label, Complex value) {
    std::cout << label << '=' << value.real() << ',' << value.imaginary() << '\n';
}

// 保留原书 f 的数据和运算次序；类型及分量接口采用本文件的命名。
void f(Complex z) {
    Complex a{2.3};
    Complex b{1 / a};
    Complex c{a + z * Complex{1, 2.3}};
    if (c != b) { c = -(b / a) + 2 * b; }
    // 原书未输出此中间结果；这里只验证补全算法得到有限分量。
    assert(std::isfinite(c.real()) && std::isfinite(c.imaginary()));
}

int main() {
    f(Complex{1, 2});
    const Complex left{1, 2};
    const Complex right{3, -1};
    print("sum", left + right);
    print("difference", left - right);
    print("product", left * right);
    print("quotient", (left * right) / right);
    print("negative", -left);
    // 整数 2 可经标准转换和单实数构造成为 Complex，再选择非成员乘法。
    print("scaled", 2 * left);
    const Complex round_trip = (left * right) / right;
    // 乘除往返可能产生舍入差异；只检查合理误差界，不断言浮点精确相等。
    assert(std::abs(round_trip.real() - left.real()) < 1e-10);
    assert(std::abs(round_trip.imaginary() - left.imaginary()) < 1e-10);
    std::cout << "different=" << std::boolalpha << (left != right) << '\n';
}
