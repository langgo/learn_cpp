/*
文件：examples/05_classes/05_01_encapsulated_temperature_invariant.cpp
示例：温度类的构造约束与只读换算
作用：把摄氏零度换算成华氏 32 度，再尝试创建低于绝对零度的温度，确认创建失败。
知识点：
  - 构造函数检查温度下限，私有成员让调用者不能直接绕过检查。
  - NaN 参与 >= 比较时结果为假，所以本例也拒绝 NaN，但仍允许正无穷。
  - 查询不修改对象，浮点结果用误差范围检查。
背景与标准：
  对应《A Tour of C++》第三版 §5.1；书内第 53 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

class Temperature {
public:
    // 拒绝低于 -273.15 的值和 NaN；当前接口仍允许正无穷。
    explicit Temperature(double celsius) : celsius_{celsius} {
        // NaN 与任何数的 >= 比较都为假，因此取反同时拒绝 NaN 和低于下界的值。
        if (!(celsius >= -273.15)) { throw std::out_of_range{"temperature"}; }
    }

    double fahrenheit() const noexcept { return celsius_ * 1.8 + 32; }

private:
    double celsius_;
};

int main() {
    const Temperature freezing{0};

    assert(std::abs(freezing.fahrenheit() - 32) < 1e-10);

    std::cout << "freezing=" << freezing.fahrenheit() << '\n';

    bool rejected = false;
    try { const Temperature invalid{-300}; (void)invalid; }
    catch (const std::out_of_range&) { rejected = true; }

    assert(rejected); // 无效对象不能进入正常使用路径。

    std::cout << "invalid rejected=" << std::boolalpha << rejected << '\n';
}
