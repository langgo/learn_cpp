// 对应《A Tour of C++》第三版 §9.3.4；原书第 123—124 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；宏所需头文件与模块共存。

#include <cassert>
import std;

int main()
{
    const std::vector<int> values{1, 2, 3};
    // 显式包含各名称所属的标准头文件，不依赖间接包含。
    const auto position = std::find(values.begin(), values.end(), 2);
    assert(position != values.end());
    std::cout << "found: " << *position << "; abs: " << std::abs(-4)
              << "; sqrt: " << std::sqrt(9.0) << '\n';
}
