#include <iostream>
#include <array>
#include <cstddef>
#include <version>
#if __has_include(<mdspan>)
#include <mdspan>
#endif

int main() {
#if defined(__cpp_lib_mdspan) && __cpp_lib_mdspan >= 202207L
    std::array<int, 6> data{1, 2, 3, 4, 5, 6};
    // 视图借用数组；底层元素必须覆盖视图的整个使用期间。
    std::mdspan<int, std::extents<std::size_t, 2, 3>> matrix{data.data()};
    // 默认布局下最后一维变化最快，本次下标位于有效范围内。
    std::cout << matrix[1, 2] << " " << matrix.extent(0) << "\n";
    matrix[0, 1] = 9;
    std::cout << data[1] << "\n";
// 缺少实现时仅输出提示，下面没有执行多维视图接口。
#else
    std::cout << "mdspan unavailable: standard branch not executed\n";
#endif
}
