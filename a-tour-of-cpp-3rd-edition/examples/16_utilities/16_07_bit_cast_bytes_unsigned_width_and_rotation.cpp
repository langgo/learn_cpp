/*
文件：examples/16_utilities/16_07_bit_cast_bytes_unsigned_width_and_rotation.cpp
示例：把整数复制成字节再恢复，统计和旋转无符号整数的位
作用：把 32 位整数复制为字节数组再恢复，组合字节标志，计算 1 位数量和有效位宽，并验证循环移位往返。
知识点：
  - bit_cast 复制内存字节，两种类型要同样大且可平凡复制，复制出的字节也要是目标类型的合法值。
  - byte 保存一个字节，可以做位运算；用 to_integer 明确转成整数。
  - bit_width、popcount 和旋转用于无符号整数；本例恢复原值不依赖字节的排列顺序。
背景与标准：
  对应《A Tour of C++》第 3 版 §16.7（Bit Manipulation）；书页 224。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
*/

#include <cassert>

import std;

int main()
{
    const std::uint32_t value = 0x01020304U;

    // 把整数的字节复制到数组，不通过指针读取尚未创建的对象。
    const auto bytes = std::bit_cast<std::array<std::byte, sizeof(value)>>(value);
    const auto recovered = std::bit_cast<std::uint32_t>(bytes);

    assert(recovered == value); // 不假定字节序。

    const std::byte flags{0b0011};

    // 按位或产生新 byte 值，flags 自身保持原来的位模式。
    const auto combined = flags | std::byte{0b0100};
    const unsigned bits = 0b1011U;

    assert(std::popcount(bits) == 3 && std::bit_width(bits) == 4);

    // 旋转按 uint32_t 的 32 位宽度把移出的位补回另一端，不像普通移位那样丢弃高位。
    const auto rotated = std::rotl(std::uint32_t{1}, 8);

    assert(rotated == 256 && std::rotr(rotated, 8) == 1);

    std::cout << "byte=" << std::to_integer<unsigned>(combined)
              << " width=" << std::bit_width(bits) << " ones=" << std::popcount(bits)
              << " rotated=" << rotated << " roundtrip=" << (recovered == value) << '\n';
}
