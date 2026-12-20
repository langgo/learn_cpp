#include <bit>
#include <cstdint>
#include <iostream>

int main() {
    // 位工具使用无符号值，避免把符号位规则混入位模式操作。
    const unsigned value{70};
    std::cout << std::bit_floor(value) << ' ' << std::bit_ceil(value) << ' '
              << std::bit_width(value) << '\n';
    std::cout << std::boolalpha << std::has_single_bit(64u) << ' '
              << (std::rotl(std::uint8_t{0b10000001}, 1) == std::uint8_t{0b00000011})
              << '\n';
    constexpr std::uint32_t bytes{0x11223344u};
    std::cout << std::hex << std::byteswap(bytes) << '\n';
    std::cout << std::boolalpha
              << (std::endian::native == std::endian::little ||
                  std::endian::native == std::endian::big)
              << '\n';
}
