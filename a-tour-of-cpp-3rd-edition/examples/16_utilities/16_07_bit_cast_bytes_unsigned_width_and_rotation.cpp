// 对应《A Tour of C++》第 3 版 §16.7（Bit Manipulation）；书页 224。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。。
#include <cassert>
import std;
int main()
{
    const std::uint32_t value = 0x01020304U;
    // 按值复制表示；不把字节缓冲区强转为不存在的对象。
    const auto bytes = std::bit_cast<std::array<std::byte, sizeof(value)>>(value);
    const auto recovered = std::bit_cast<std::uint32_t>(bytes);
    assert(recovered == value); // 不假定字节序。
    const std::byte flags{0b0011};
    const auto combined = flags | std::byte{0b0100};
    const unsigned bits = 0b1011U;
    assert(std::popcount(bits) == 3 && std::bit_width(bits) == 4);
    const auto rotated = std::rotl(std::uint32_t{1}, 8);
    assert(rotated == 256 && std::rotr(rotated, 8) == 1);
    std::cout << "byte=" << std::to_integer<unsigned>(combined)
              << " width=" << std::bit_width(bits) << " ones=" << std::popcount(bits)
              << " rotated=" << rotated << " roundtrip=" << (recovered == value) << '\n';
}
