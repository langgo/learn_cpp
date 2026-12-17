/*
文件：examples/15_pointers_and_value_containers/15_03_02_bitset_flags_shifts_and_conversion.cpp
示例：固定长度位集合的编辑、移位与整数溢出检查
作用：创建九位标志，比较字符串与整数构造结果，执行取反、移位和逐位编辑，再捕获位集合过宽时的整数转换异常。
知识点：
  - bitset 的位数固定，字符串右端对应第零位。
  - 位移返回新的位集合，移入零且丢弃移出位。
  - 位集合的值超出 unsigned long long 范围时，to_ullong 抛 overflow_error，不丢掉高位后返回。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.3.2（bitset）；书页 204。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。
*/

#include <cassert>

import std;

int main()
{
    std::bitset<9> bits{"110001111"};
    std::bitset<9> integer_bits{0b1'1000'1111};
    const auto inverted = ~bits;
    const auto shifted = bits << 2; // 移入零，移出的位被丢弃。

    assert(bits == integer_bits && (bits & inverted).none());

    std::cout << "bits=" << bits << " not=" << inverted << " shift=" << shifted << '\n';

    // 索引零表示最低位；flip、set、reset 在这里直接修改 bits 本身。
    bits.flip(0);
    bits.set(4);
    bits.reset(8);

    assert(bits.any() && !bits.all());

    std::cout << "edited=" << bits.to_string() << " count=" << bits.count()
              << " integer=" << bits.to_ullong() << '\n';

    // 高位让这个值超出整数范围时，转换会失败，不会只保留低位。
    constexpr auto kDigits = std::numeric_limits<unsigned long long>::digits;
    std::bitset<kDigits + 1> wide;

    // 把超出 unsigned long long 范围的高位设为 1，确保接下来的整数转换失败。
    wide.set(kDigits);
    try {
        static_cast<void>(wide.to_ullong());
        return 1;
    } catch (const std::overflow_error&) {
        std::cout << "wide integer overflow caught\n";
    }

    std::cout << "123=" << std::bitset<32>{123} << '\n'; // 固定显示 32 位。
}
