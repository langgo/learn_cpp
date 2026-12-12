// 对应《A Tour of C++》§3.4.3，静态断言；原书第 30 页。
// 来源说明：勘误补全：原书 const double 静态断言修为 constexpr，运行期检查另行增加。
// 区分编译时断言与运行时检查，明确 constexpr 浮点常量的用途。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <type_traits>

constexpr double light_speed = 299792.458;
// 这是本程序对实现的额外要求，不是所有 C++ 实现都保证 int 至少四字节。
static_assert(sizeof(int) >= 4, "integers are too small");
// 类型特征在编译时求值；这种类型条件常用于泛型接口要求。
static_assert(std::is_integral<int>::value, "integral type required");

void check_speed(double speed) {
    // 单位是 km/s；constexpr 使该浮点变量可用于常量表达式。
    // 原书只写 const double 并将下一断言标为正确，此例已修正为 constexpr。
    constexpr double local_max = 160.0 / (60 * 60);
    // 此比较可在编译时决定；普通函数参数 speed 不能用于同样的静态断言。
    static_assert(local_max < light_speed, "can't go that fast");
    // 输入只在运行时已知，失败通过异常报告；否定“小于”也会拒绝 NaN。
    if (speed < 0 || !(speed < light_speed)) {
        throw std::out_of_range{"invalid speed"};
    }
}

int main() {
    check_speed(0.04);
    bool rejected = false;
    try {
        check_speed(light_speed);
    } catch (const std::out_of_range&) {
        rejected = true;
    }
    // 验证与光速相等的输入被运行时契约拒绝，并非验证编译器错误。
    assert(rejected);
    std::cout << "compile-time checks passed\n";
    std::cout << "runtime speed rejected=" << std::boolalpha << rejected << '\n';
}
