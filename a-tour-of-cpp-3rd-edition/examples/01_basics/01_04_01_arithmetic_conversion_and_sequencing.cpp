/*
文件：examples/01_basics/01_04_01_arithmetic_conversion_and_sequencing.cpp
示例：算术转换、位运算与短路求值
作用：把整数和浮点数一起计算，更新整数掩码，再检查 && 是否跳过右侧递增。
知识点：
  - 混合算术先转换类型；浮点数转整数会舍弃小数，舍弃后的结果必须在目标类型范围内。
  - 位运算逐位处理整数，逻辑 && 则判断真假。
  - 短路会跳过不需要计算的右侧；多次修改分开写，避免依赖未指定的顺序。
背景与标准：
对应《A Tour of C++》第 3 版 §1.4.1，原书第 7–8 页。
运行补充：本例补齐可执行程序和结果检查；原书片段、原数据和必要修正见对应文档。
最低标准：C++23（标准库模块）；不使用模块导入时，本运行补充最低需要 C++11；具体规则见本节文档。
*/

#include <cassert>

import std;

int main()
{
    double value{2.2};
    int count{7};

    // 先把 count 转成 double 再相加，把浮点结果保存到 value。
    value = value + count;

    // 转换会舍弃小数部分；舍弃后的整数必须在 int 的范围内，否则是未定义行为。
    count = static_cast<int>(value * count);

    assert(count == 64);

    unsigned bits{0x0f};
    bits &= 0x0a;
    bits |= 0x10;
    bits ^= 0x02;

    assert(bits == 24);

    int calls{0};

    // 左侧是 false，&& 跳过右侧，所以不会递增 calls。
    const bool result{false && (++calls > 0)};

    assert(!result && calls == 0);

    // ++ 和 -- 无论写在前面还是后面都会修改变量；这里把各次修改分开写。
    int step{5};
    step += 3;
    ++step;
    --step;
    step -= 2;
    step *= 3;
    step /= 2;
    step %= 5;

    std::cout << "mixed = " << value << ", truncated = " << count << '\n';
    std::cout << "bits = " << bits << ", remainder = " << 7 % 3 << '\n';
    std::cout << std::boolalpha << "short circuit = " << result
              << ", calls = " << calls << ", step = " << step << '\n';
}
