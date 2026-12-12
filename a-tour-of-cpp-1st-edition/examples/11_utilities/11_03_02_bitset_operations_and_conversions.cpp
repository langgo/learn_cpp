// 对应《A Tour of C++》§11.3.2（bitset）；原书第 123 页。
// 重点：固定宽度的位运算、转换和输出顺序，不依赖机器整数宽度。

#include <cassert>
#include <bitset>
#include <climits>
#include <iostream>

void binary(int i)
{
    // 保留原书显示 int 全部位的任务，以 CHAR_BIT 代替八位字节假设。
    std::bitset<CHAR_BIT*sizeof(int)> bits = static_cast<unsigned long long>(i);
    std::cout << bits.to_string() << '\n';
}
void binary2(int i)
{
    std::bitset<CHAR_BIT*sizeof(int)> bits = static_cast<unsigned long long>(i);
    std::cout << bits << '\n';
}

int main()
{
    // 字符串高位在左；下标 0 是最右侧的最低位。
    std::bitset<9> text_bits{"110001111"};
    // 整数构造保留九位，399 与字符串表示相同值。
    std::bitset<9> integer_bits{399};
    // 只取反这九位；原值与反码按位与得到全零。
    auto inverse = ~text_bits;
    auto intersection = text_bits & inverse;
    // 左移时右侧补零，高位舍弃；原书结果应更正为 000111100。
    auto shifted = text_bits << 2;
    assert(text_bits == integer_bits && intersection.none());
    // 本值可装入整数；更大 bitset 的 to_ullong 可能抛出 overflow_error。
    assert(text_bits.to_ullong() == 399);
    // 文本和流输出均高位在左，不依赖 int 宽度。
    std::cout << text_bits.to_string() << '\n';
    std::cout << inverse << '\n' << intersection << '\n' << shifted << '\n';
    // count 统计置位数，to_ullong 转回整数。
    std::cout << "integer=" << text_bits.to_ullong() << " count=" << text_bits.count() << '\n';
    // 原书两种输出接口均以 123 为输入；宽度取决于 int 的实现。
    binary(123);
    binary2(123);
}
