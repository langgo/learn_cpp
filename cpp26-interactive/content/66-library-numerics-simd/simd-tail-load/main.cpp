#include <array>
#include <iostream>
#include <simd>
#include <span>

int main() {
    using Four = std::simd::vec<int, 4>;
    const std::array source{0, 9};
    // 读取短尾段时，为缺少的通道提供零。
    const auto values = std::simd::partial_load<Four>(std::span{source});
    std::cout << int(values[0]) << ' ' << int(values[1]) << ' ' << int(values[2]) << ' '
              << int(values[3]) << '\n';
    for (std::size_t i = 0; i < source.size(); ++i)
        std::cout << (i == 0 ? "" : " ") << int(values[i]);
    std::cout << '\n';
}
