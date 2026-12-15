/*
文件：examples/01_basics/01_06_constexpr_consteval_and_runtime_effects.cpp
示例：常量求值与运行期副作用
作用：比较 constexpr 和 consteval 的调用要求，计算常量幂，再用运行期调用修改原整数。
知识点：
  - constexpr 函数可以在编译期计算，也可以接收运行期参数。
  - 通常调用 consteval 函数时，必须得到常量表达式。
  - 编译期求值如果进入抛异常分支，就不能得到合法的常量表达式。
  - constexpr 不保证没有副作用，运行期仍可通过引用修改原对象。
背景与标准：
对应《A Tour of C++》第 3 版 §1.6，原书第 10–11 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++20；具体规则见本节文档。
*/

#include <cassert>

import std;

constexpr double square(double value) { return value * value; }

consteval double compile_square(double value) { return value * value; }

// 返回 value 的非负整数次幂；指数为 0 时返回 1，负指数会抛出 invalid_argument。
constexpr double nth(double value, int exponent)
{
    // 运行期到这里会抛异常；编译期求值到这里则不能得到合法的常量表达式。
    if (exponent < 0) {
        throw std::invalid_argument{"negative exponent"};
    }

    double result{1};
    for (int index{0}; index < exponent; ++index) {
        result *= value;
    }

    return result;
}

// 把引用绑定的整数加 1，再返回新值；constexpr 不会阻止运行期修改原整数。
constexpr int bump(int& value)
{
    return ++value;
}

int main()
{
    constexpr int kLimit{17};
    constexpr double power{nth(2, 5)};

    // 这里调用 consteval 函数，必须在编译期得到结果，不能用普通运行期变量作为实参。
    constexpr double compile_result{compile_square(17)};

    static_assert(power > 31 && power < 33, "constant exponentiation");

    int variable{17};
    const double root{std::sqrt(variable)};

    // 这里不要求编译期求值，square 可以在运行期执行；优化器也可能提前算出结果。
    const double runtime_result{square(variable)};
    const int changed{bump(variable)};

    assert(changed == 18 && variable == 18);

    std::cout << "limit = " << kLimit << ", power = " << power << '\n';
    std::cout << "compile square = " << compile_result
              << ", runtime square = " << runtime_result << '\n';
    std::cout << "root = " << root << ", runtime side effect = " << variable << '\n';
}
