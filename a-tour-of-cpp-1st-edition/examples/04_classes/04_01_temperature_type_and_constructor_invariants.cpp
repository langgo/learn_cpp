// 对应《A Tour of C++》§4.1，引言；原书第 33 页。
// 来源说明：补充示例：原书引言没有温度程序，本代码以类表达状态约束。
// 用类把温度概念、初始化约束和转换规则表示在代码中。
// 最低所需标准：C++11。
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

// 对象状态由类接口控制；这里的“概念”指设计意图，不是 C++20 的 concept 语法。
class Temperature {
public:
    // 先初始化成员，再检查允许的最低温度；失败抛异常，不产生完整的 Temperature 对象。
    // explicit 要求调用者明确创建温度对象，避免任意 double 被隐式当作温度。
    explicit Temperature(double celsius) : celsius_{celsius} {
        // 此条件拒绝低于绝对零度的值，也拒绝无法满足大于等于下界这一条件的 NaN。
        if (!(celsius >= -273.15)) { throw std::out_of_range{"below absolute zero"}; }
    }
    double celsius() const noexcept { return celsius_; }
    // const 读取不修改对象，noexcept 表示异常不能逃出；换算规则由成员接口统一提供。
    double fahrenheit() const noexcept { return celsius_ * 1.8 + 32; }
private:
    double celsius_;
};

int main() {
    const Temperature freezing{0};
    // 以冰点这个确定输入核对换算，用误差界避免依赖浮点精确相等。
    assert(std::abs(freezing.fahrenheit() - 32) < 1e-10);
    std::cout << "celsius=" << freezing.celsius()
              << ", fahrenheit=" << freezing.fahrenheit() << '\n';
    try {
        // 构造阶段验证约束，让无效状态不能进入正常使用路径。
        const Temperature invalid{-300};
        (void)invalid;
    } catch (const std::out_of_range& error) {
        std::cout << error.what() << '\n';
    }
}
