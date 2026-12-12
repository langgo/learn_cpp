// 对应《A Tour of C++》第三版 §9.2；原书第 120—121 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    auto owner = std::make_unique<std::vector<int>>(std::initializer_list<int>{2, 4, 6});
    // span 借用容器中的元素，容器的寿命由 unique_ptr 控制。
    std::span<const int> view{*owner};
    std::optional<int> sum{0};
    for (int value : view) *sum += value;
    const std::complex<double> number{3, 4};
    using namespace std::chrono_literals;
    const auto duration = 2s + 500ms;
    assert(sum.value() == 12 && duration.count() == 2500);
    std::cout << "sum: " << *sum << "; norm: " << std::norm(number)
              << "; milliseconds: " << duration.count() << '\n';
}
