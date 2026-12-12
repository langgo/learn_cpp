// 对应《A Tour of C++》§3.3，命名空间；原书第 26 页。
// 来源说明：原例补全：保留原书 1+2i 数据；复数平方根算法委托给标准库，名称作了调整。
// 用命名空间隔离自定义复数和 sqrt，区分限定名与局部 using 指令。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <complex>
#include <iostream>

// 该作用域中的名字属于 MyCode，与 std 中的同名类型和函数分开。
namespace MyCode {
class Complex {
public:
    Complex(double real, double imaginary) : real_{real}, imaginary_{imaginary} {}
    double real() const { return real_; }
    double imaginary() const { return imaginary_; }
private:
    double real_;
    double imaginary_;
};

// 按值传入自己的类型；此函数不是标准库针对 double 的 sqrt。
Complex sqrt(Complex value) {
    // 原书没有给出复数算法；委托给标准库，保留非零虚部的原调用数据。
    const auto result = std::sqrt(std::complex<double>{value.real(), value.imaginary()});
    // 平方根平方后应近似得到原输入，检查算法补全而不依赖浮点精确相等。
    assert(std::abs(result * result - std::complex<double>{value.real(), value.imaginary()}) < 1e-10);
    return {result.real(), result.imag()};
}

int run() {
    // 当前命名空间中的非限定调用找到 MyCode::sqrt，参数类型也属于 MyCode。
    const auto result = sqrt(Complex{1, 2});
    // using 指令仅影响 run 的局部名字查找，所以这里可写 cout。
    // 公共头文件不应放这种指令，以免改变所有包含者的名字查找环境。
    using namespace std;
    cout << '{' << result.real() << ',' << result.imaginary() << "}\n";
    return 0;
}
}

// 真正程序入口位于全局命名空间；限定名把工作交给自己的命名空间入口。
int main() { return MyCode::run(); }
