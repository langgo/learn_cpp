// 对应《A Tour of C++》第三版 §9.1；原书第 119—120 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::vector<int> values{3, 1, 3, 2};
    // 使用库算法完成排序与相邻去重，无需自行实现数据结构。
    std::ranges::sort(values);
    const auto tail = std::ranges::unique(values);
    values.erase(tail.begin(), tail.end());
    assert((values == std::vector<int>{1, 2, 3}));
    for (int value : values) std::cout << value << ' ';
    std::cout << '\n';
}
