// 对应《A Tour of C++》第三版 §5.2.1；书内第 55 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Complex {
public:
    Complex(double real, double imag) : real_{real}, imag_{imag} {}
    Complex(double real) : real_{real}, imag_{0} {}
    Complex() : real_{0}, imag_{0} {}
    double real() const noexcept { return real_; }
    double imag() const noexcept { return imag_; }
    void real(double value) noexcept { real_ = value; }
    void imag(double value) noexcept { imag_ = value; }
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
    Complex& operator/=(Complex other) {
        const double denominator = other.real_ * other.real_ + other.imag_ * other.imag_;
        if (denominator == 0) { throw std::domain_error{"zero divisor"}; }
        const double real = (real_ * other.real_ + imag_ * other.imag_) / denominator;
        const double imag = (imag_ * other.real_ - real_ * other.imag_) / denominator;
        real_ = real; imag_ = imag; return *this;
    }
private:
    double real_;
    double imag_;
};

// 对称操作不需要访问私有表示，两个操作数都允许相同转换。
Complex operator+(Complex left, Complex right) { return left += right; }
Complex operator-(Complex left, Complex right) { return left -= right; }
Complex operator*(Complex left, Complex right) { return left *= right; }
Complex operator/(Complex left, Complex right) { return left /= right; }
Complex operator-(Complex value) { return {-value.real(), -value.imag()}; }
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
