// 对应《A Tour of C++》第 3 版 §15.3.2（bitset）；书页 204。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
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
    bits.flip(0);
    bits.set(4);
    bits.reset(8);
    assert(bits.any() && !bits.all());
    std::cout << "edited=" << bits.to_string() << " count=" << bits.count()
              << " integer=" << bits.to_ullong() << '\n';
    // 位数超过整数表示能力时，转换失败，不截断高位。
    constexpr auto kDigits = std::numeric_limits<unsigned long long>::digits;
    std::bitset<kDigits + 1> wide;
    wide.set(kDigits);
    try {
        static_cast<void>(wide.to_ullong());
        return 1;
    } catch (const std::overflow_error&) {
        std::cout << "wide integer overflow caught\n";
    }
    std::cout << "123=" << std::bitset<32>{123} << '\n'; // 固定显示 32 位。
}
