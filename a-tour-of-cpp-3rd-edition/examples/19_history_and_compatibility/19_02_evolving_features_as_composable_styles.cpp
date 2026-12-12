// 对应《A Tour of C++》第 3 版 §19.2（C++ Feature Evolution）；原书第 263 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    // 将 C++11 初始化和 range-for 与 C++20 views 结合，完成一个数据处理步骤。
    const std::vector<int> values{1, 2, 3, 4};
    auto even = values | std::views::filter([](int value) { return value % 2 == 0; });
    int total = 0;
    for (int value : even) total += value;
    assert(total == 6);
    std::cout << "even_sum=" << total << '\n';
}
