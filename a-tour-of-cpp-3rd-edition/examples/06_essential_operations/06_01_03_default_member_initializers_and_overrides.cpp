// 对应《A Tour of C++》第三版 §6.1.3；书内第 74 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Complex {
public:
    Complex() = default;
    Complex(double real) : real_{real} {}
    Complex(double real, double imag) : real_{real}, imag_{imag} {}
    double real() const noexcept { return real_; }
    double imag() const noexcept { return imag_; }
private:
    double real_ = 0;
    double imag_ = 0; // 构造函数未显式初始化该成员时，采用这个初值。
};

int main() {
    const Complex zero;
    const Complex real{3};
    const Complex pair{3, 4};
    assert(std::abs(zero.real()) < 1e-10 && std::abs(real.imag()) < 1e-10);
    std::cout << "default=" << zero.real() << ',' << zero.imag() << '\n';
    std::cout << "single=" << real.real() << ',' << real.imag() << '\n';
    std::cout << "pair=" << pair.real() << ',' << pair.imag() << '\n';
}
