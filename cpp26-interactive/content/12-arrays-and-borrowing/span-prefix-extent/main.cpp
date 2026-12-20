#include <cstddef>
#include <iostream>
#include <span>

int main() {
    int data[4]{1, 2, 3, 4};
    const std::span<int> whole{data};
    const auto fixed_prefix = whole.first<2>();
    const std::size_t count = 2;
    const auto runtime_prefix = whole.first(count);
    std::cout << "prefix sizes " << fixed_prefix.size() << ' ' << runtime_prefix.size()
              << '\n';
    std::cout << "extents " << fixed_prefix.extent << ' ' << std::boolalpha
              << (runtime_prefix.extent == std::dynamic_extent) << '\n';
    // 动态转固定前先检查实际长度，再使用显式构造。
    if (runtime_prefix.size() == 2) {
        const std::span<int, 2> exact{runtime_prefix};
        std::cout << "converted " << exact.size() << '\n';
    } else {
        std::cout << "size mismatch\n";
    }
}
