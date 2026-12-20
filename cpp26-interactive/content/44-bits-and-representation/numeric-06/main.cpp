#include <iostream>
#include <bitset>
#include <cstddef>

int main() {
    // byte 不直接做普通整数算术；bitset 表示固定数量的位，两者接口不同。
    std::byte value{0b0011};
    std::byte mask{0b0001};
    std::cout << std::to_integer<unsigned>(value & mask) << "\n";
    std::bitset<4> bits{10};
    std::cout << bits << " " << bits.count() << "\n";
}
