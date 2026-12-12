// 对应《A Tour of C++》第 3 版 §19.3（C/C++ Compatibility）；原书第 268 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

// 此函数使用 C 与 C++ 都能表达的参数和返回值。
int sum_values(const int* values, int count)
{
    int total = 0;
    for (int i = 0; i < count; ++i) total += values[i];
    return total;
}
int main()
{
    const int values[]{1, 2, 3};
    const int total = sum_values(values, 3);
    assert(total == 6);
    // <cstdio> 提供 std 命名空间中的名称；这里不依赖它同时提供全局名称。
    std::printf("common_sum=%d\n", total);
}
