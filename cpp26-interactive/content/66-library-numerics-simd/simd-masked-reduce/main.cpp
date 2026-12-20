#include <iostream>
#include <simd>

int main() {
    const std::simd::vec<int, 4> readings([](auto lane) {
        return 1 + static_cast<int>(lane);
    });
    const int threshold = 2;
    // 比较产生掩码，原向量仍保存全部读数。
    const auto selected = readings > threshold;
    std::cout << std::simd::reduce(readings) << ' '
              << std::simd::reduce(readings, selected) << '\n';
}
