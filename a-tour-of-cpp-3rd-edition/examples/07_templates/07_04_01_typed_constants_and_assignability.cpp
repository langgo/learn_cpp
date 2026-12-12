// 对应《A Tour of C++》第三版 §7.4.1，书第 99 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：变量模板。
import std;

template<typename T>
constexpr T kViscosity = static_cast<T>(0.4);

template<typename T>
constexpr std::array<T, 3> kExternalAcceleration{
    T{}, static_cast<T>(-9.8), T{}
};

template<typename Target, typename Source>
constexpr bool kAssignable = std::is_assignable<Target&, Source>::value;

int main()
{
    static_assert(kAssignable<double, int>);
    static_assert(!kAssignable<int, std::string>);
    const auto acceleration = kExternalAcceleration<float>;
    // 数学常量和浮点输出为本次运行结果，不以精确相等断言。
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "viscosity=" << 2 * kViscosity<double> << " acceleration=" << acceleration[1] << '\n';
    std::cout << std::setprecision(3) << "pi=" << std::numbers::pi_v<double>
              << " log2e=" << std::numbers::log2e_v<double> << '\n';
    std::cout << "int accepts string: " << std::boolalpha << kAssignable<int, std::string> << '\n';
}
