// 对应《A Tour of C++》第三版 §9.4；原书第 124—124 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    std::vector<int> values{9, 2, 5};
    // 显式选择标准范围算法，并包含标准要求的头文件。
    std::ranges::sort(values);
    assert(values.front() == 2);
    std::cout << "standard library minimum: " << values.front() << '\n';
}
