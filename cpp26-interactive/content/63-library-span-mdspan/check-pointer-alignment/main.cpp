#include <cstddef>
#include <iostream>
#include <memory>

int main() {
    static_assert(sizeof(float) == 4);
    alignas(32) float row[8]{8, 9};
    const auto offset = 1u;
    const auto base_ok = std::is_sufficiently_aligned<32>(row);
    float *selected = row + offset;
    const auto selected_ok = std::is_sufficiently_aligned<32>(selected);

    // 先确认地址，再将对齐保证交给编译器。
    auto *access = selected_ok ? std::assume_aligned<32>(selected) : selected;
    std::cout << base_ok << ' ' << selected_ok << ' ' << *access << '\n';
}
