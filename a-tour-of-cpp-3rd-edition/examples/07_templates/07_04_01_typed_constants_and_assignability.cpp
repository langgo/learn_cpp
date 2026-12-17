/*
文件：examples/07_templates/07_04_01_typed_constants_and_assignability.cpp
示例：变量模板、类型化常量与可赋值性查询
作用：为指定类型创建黏度常量和加速度数组，检查能否赋值，并按指定精度输出数学常量。
知识点：
  - 换一个模板类型，就得到使用该类型保存的常量或数组。
  - is_assignable 检查赋值表达式，左值目标由 Target& 表示。
  - C++20 的 numbers 提供指定类型的数学常量；调整输出精度只改变显示，不改变变量里的值。
背景与标准：
  对应《A Tour of C++》第三版 §7.4.1，书第 99 页起。
  最低标准：C++23（标准库模块）；不使用模块导入时，可运行版本的最低标准为 C++20；主题：变量模板。
*/

import std;

template<typename T>
constexpr T kViscosity = static_cast<T>(0.4);

template<typename T>
constexpr std::array<T, 3> kExternalAcceleration{
    T{}, static_cast<T>(-9.8), T{}
};

// Target& 代表赋值表达式左侧的对象；这里只检查能不能赋值，不检查赋值后具体得到什么数值。
template<typename Target, typename Source>
constexpr bool kAssignable = std::is_assignable<Target&, Source>::value;

int main()
{
    static_assert(kAssignable<double, int>);
    static_assert(!kAssignable<int, std::string>);

    // 这里选用 float 版本的数组，-9.8 会转换成 float 保存。
    const auto acceleration = kExternalAcceleration<float>;

    // 数学常量和浮点数值是本次运行的输出，不做精确相等断言。
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "viscosity=" << 2 * kViscosity<double> << " acceleration=" << acceleration[1] << '\n';
    std::cout << std::setprecision(3) << "pi=" << std::numbers::pi_v<double>
              << " log2e=" << std::numbers::log2e_v<double> << '\n';
    std::cout << "int accepts string: " << std::boolalpha << kAssignable<int, std::string> << '\n';
}
