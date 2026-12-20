#include <algorithm>
#include <functional>
#include <iostream>
#include <ranges>
#include <version>
#include <vector>

int main() {
#if defined(__cpp_lib_ranges_chunk) && __cpp_lib_ranges_chunk >= 202202L &&            \
    defined(__cpp_lib_ranges_slide) && __cpp_lib_ranges_slide >= 202202L &&            \
    defined(__cpp_lib_ranges_fold) && __cpp_lib_ranges_fold >= 202207L
    std::vector<int> values{1, 2, 3, 4, 5};
    // chunk 分成不重叠组，slide 则生成彼此重叠的窗口。
    std::cout << "chunk:";
    for (auto part : values | std::views::chunk(2)) {
        std::cout << " [";
        for (int value : part) {
            std::cout << value << ' ';
        }
        std::cout << ']';
    }
    std::cout << "\nslide:";
    for (auto window : values | std::views::slide(3)) {
        std::cout << " [";
        for (int value : window) {
            std::cout << value << ' ';
        }
        std::cout << ']';
    }
    std::cout << "\nfold " << std::ranges::fold_left(values, 10, std::minus<>{})
              << '\n';
#else
    std::cout << "C++23 range windows/fold unavailable\n";
#endif
}
