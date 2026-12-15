/*
文件：examples/01_basics/01_10_named_constants_and_small_operations.cpp
示例：命名边界与小型计算函数
作用：把分数上限定义为常量，计算 42 的双倍奖励 84，再检查它是否在允许范围内。
知识点：
  - constexpr 常量给固定上限起名，使用时不用重复写数字。
  - doubled 负责计算，valid_score 负责检查范围，可以分别调用。
  - auto 根据初值确定 bonus 的类型，不改变计算规则。
背景与标准：
对应《A Tour of C++》第 3 版 §1.10，原书第 19–20 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

#include <cassert>

import std;

constexpr int kMaximumScore{100};

constexpr int doubled(int value) { return 2 * value; }

// 检查 value 是否从 0 到 kMaximumScore，包含两个端点；上限使用同一个命名常量。
bool valid_score(int value)
{
    return value >= 0 && value <= kMaximumScore;
}

int main()
{
    const int score{42};

    // doubled 返回 int，所以 bonus 推导为 int；本例算出的 84 没有超出 int 范围。
    auto bonus = doubled(score);

    // 同时检查下限和上限，两个端点都允许。
    const bool valid{valid_score(bonus)};

    assert(valid);

    std::cout << std::boolalpha << "bonus = " << bonus << ", valid = " << valid << '\n';
    std::cout << "limit = " << kMaximumScore << '\n';
}
