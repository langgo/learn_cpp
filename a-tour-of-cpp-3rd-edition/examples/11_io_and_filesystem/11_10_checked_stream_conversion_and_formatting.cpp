// 对应《A Tour of C++》第三版 §11.10；原书第 154—156 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    // 仅使用 C++ I/O 时，在首次 I/O 前解除 C stdio 同步。
    std::ios_base::sync_with_stdio(false);
    std::istringstream input{"42"};
    int value = 0;
    if (!(input >> value)) return 1;
    const auto output = std::format("checked value: {}", value);
    assert(value == 42 && output == "checked value: 42");
    std::cout << output << '\n';
}
