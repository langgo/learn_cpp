#include <iostream>
#include <bit>
#include <cstdint>
#include <limits>

#if defined(UINT32_MAX)
template <class Float> void show_representation() {
    using Limits = std::numeric_limits<Float>;
    // 只在同大小的 IEEE 二进制 32 位格式和一致的标量字节序上演示。
    constexpr bool binary32 = sizeof(Float) == sizeof(std::uint32_t) &&
                              Limits::is_iec559 && Limits::radix == 2 &&
                              Limits::digits == 24 && Limits::min_exponent == -125 &&
                              Limits::max_exponent == 128;
    constexpr bool uniform_endian = std::endian::native == std::endian::little ||
                                    std::endian::native == std::endian::big;
    if constexpr (binary32 && uniform_endian) {
        constexpr Float value{1.0F};
        auto bits = std::bit_cast<std::uint32_t>(value);
        std::cout << bits << " " << static_cast<std::uint32_t>(value) << "\n";
    } else
        std::cout << "representation unsupported\n";
}
#else
template <class Float> void show_representation() {
    std::cout << "uint32 unavailable\n";
}
#endif

int main() {
    // bit_cast 复制对象表示，要求大小与类型满足接口条件，不是数值转换。
    show_representation<float>();
}
