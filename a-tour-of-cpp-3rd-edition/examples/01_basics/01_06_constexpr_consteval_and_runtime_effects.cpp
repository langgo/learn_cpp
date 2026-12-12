// 对应《A Tour of C++》第 3 版 §1.6，原书第 10–11 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；教学重点见本节文档。

#include <cassert>
import std;

constexpr double square(double value) { return value * value; }
consteval double compile_square(double value) { return value * value; }

constexpr double nth(double value, int exponent)
{
    // 显式检查指数非负的前提；有效常量求值不能进入抛异常分支。
    if (exponent < 0) {
        throw std::invalid_argument{"negative exponent"};
    }
    double result{1};
    for (int index{0}; index < exponent; ++index) {
        result *= value;
    }
    return result;
}

constexpr int bump(int& value)
{
    // constexpr 不保证函数无副作用；运行期调用可以修改调用者的对象。
    return ++value;
}

int main()
{
    constexpr int kLimit{17};
    constexpr double power{nth(2, 5)};
    constexpr double compile_result{compile_square(17)};
    static_assert(power > 31 && power < 33, "constant exponentiation");
    int variable{17};
    const double root{std::sqrt(variable)};
    const double runtime_result{square(variable)};
    const int changed{bump(variable)};
    assert(changed == 18 && variable == 18);
    std::cout << "limit = " << kLimit << ", power = " << power << '\n';
    std::cout << "compile square = " << compile_result
              << ", runtime square = " << runtime_result << '\n';
    std::cout << "root = " << root << ", runtime side effect = " << variable << '\n';
}
