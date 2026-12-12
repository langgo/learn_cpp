// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
// 对应《A Tour of C++》第三版 §17.9；书页 234—235。
// 重点：数学常量类型影响表达式精度，变量模板可以扩充常量。
#include <cassert>
import std;

// 常量与类型参数绑定；不向 std 命名空间添加自己的常量。
template<typename T>
constexpr T tau_v = T{2} * std::numbers::pi_v<T>;
constexpr double kTau = tau_v<double>;

int main()
{
    const float radius = 1.25F;
    // pi 的类型是 double，因此浮点半径在乘法中提升为 double。
    const double wide_area = std::numbers::pi * radius * radius;
    const float narrow_area = std::numbers::pi_v<float> * radius * radius;
    static_assert(std::is_same_v<decltype(std::numbers::pi), const double>);
    static_assert(std::is_same_v<decltype(std::numbers::pi_v<float>), const float>);
    assert(std::abs(wide_area - static_cast<double>(narrow_area)) < 1e-5);
    std::cout << std::setprecision(16) << "double area=" << wide_area
              << " float area=" << narrow_area << '\n';
    // 两种名称都在 std::numbers，下面完整展示原书的常量清单。
    using namespace std::numbers;
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "e=" << e << " log2e=" << log2e << " log10e=" << log10e << '\n';
    std::cout << "pi=" << pi << " inv_pi=" << inv_pi << " inv_sqrtpi=" << inv_sqrtpi << '\n';
    std::cout << "ln2=" << ln2 << " ln10=" << ln10 << " sqrt2=" << sqrt2 << '\n';
    std::cout << "sqrt3=" << sqrt3 << " inv_sqrt3=" << inv_sqrt3
              << " egamma=" << egamma << " phi=" << phi << '\n';
    std::cout << "tau=" << kTau << " tau<float>=" << tau_v<float> << '\n';
}
