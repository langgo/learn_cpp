#include <iostream>
#include <utility>

#if __has_include(<mdspan>)
#include <mdspan>
#endif

template <class View>
    requires(View::rank() == 2)
void restore(View line) {
    // 视图按值传递，写入仍落到底层阵列。
    line[0, 0] = 42;
}

int main() {
#if __cpp_lib_submdspan >= 202306L
    int values[]{10, 11, 12, 20, 21, 22};
    std::mdspan grid(values, std::extents{2, 3});
    const int row = 1;
    if (row >= 0 && row < grid.extent(0)) {
        auto selected = std::submdspan(grid, std::pair{row, row + 1}, std::full_extent);
        restore(selected);
    }
    std::cout << grid[0, 0] << ' ' << grid[1, 0] << '\n';
#else
    // 本机没有接口时仅报告检测结果。
    std::cout << "submdspan unavailable: standard branch not executed\n";
#endif
}
