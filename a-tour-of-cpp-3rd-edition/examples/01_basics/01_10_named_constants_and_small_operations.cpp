// 对应《A Tour of C++》第 3 版 §1.10，原书第 19–20 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；教学重点见本节文档。

#include <cassert>
import std;

constexpr int kMaximumScore{100};
constexpr int doubled(int value) { return 2 * value; }

bool valid_score(int value)
{
    // 为边界值命名，避免多个函数重复硬编码同一规则。
    return value >= 0 && value <= kMaximumScore;
}

int main()
{
    const int score{42};
    auto bonus = doubled(score);
    const bool valid{valid_score(bonus)};
    assert(valid);
    std::cout << std::boolalpha << "bonus = " << bonus << ", valid = " << valid << '\n';
    std::cout << "limit = " << kMaximumScore << '\n';
}
