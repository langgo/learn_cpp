// 对应《A Tour of C++》§1.10，原书第 14 页。
// 来源说明：补充示例：原书 Advice 没有分数程序，代码应用命名常量和短函数建议。
// 教学重点：实践原书建议：命名常量、短函数、就地初始化和明确的逻辑操作。

#include <cassert>
#include <iostream>

// 给范围上限命名，避免在判断函数中散落含义不明的数字；constexpr 可用于编译期上下文。
constexpr int maximum_score{100};

// 函数只负责加倍这一逻辑操作；既可用于常量表达式，也可接收普通实参。
constexpr int doubled(int value)
{
    return 2 * value;
}

// 把有效范围判断独立命名；&& 将下界和上界约束组合为一个 bool。
bool valid_score(int value)
{
    return value >= 0 && value <= maximum_score;
}

int main()
{
    // 常量说明边界；函数名说明判断意图。
    // 显式类型用列表初始化，局部常量不允许随后改写。
    const int score{42};
    // 按原书建议，auto 采用 = 初始化；从函数返回类型推导为 int。
    auto bonus = doubled(score);
    // 先检查结果是否满足范围约束，再显示结果；主函数只组合已有操作。
    assert(valid_score(bonus));
    std::cout << std::boolalpha;
    std::cout << "bonus = " << bonus << ", valid = " << valid_score(bonus) << '\n';
    std::cout << "limit = " << maximum_score << '\n';
}
