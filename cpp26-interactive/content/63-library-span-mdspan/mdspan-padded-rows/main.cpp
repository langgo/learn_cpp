#include <array>
#include <iostream>
#include <mdspan>

int main() {
    std::array<int, 8> buffer{1, 2, 3, 90, 4, 5, 6, 91};
    using Extent = std::extents<int, 2, 3>;
    // 每行的开始位置按四个元素对齐。
    using Layout = std::layout_right_padded<4>;
    std::mdspan<int, Extent, Layout> view{buffer.data(), Extent{}};
    std::cout << view[1, 0] << ' ' << view.mapping().stride(0) << ' '
              << view.mapping().required_span_size() << ' '
              << view.mapping().is_exhaustive() << '\n';
}
