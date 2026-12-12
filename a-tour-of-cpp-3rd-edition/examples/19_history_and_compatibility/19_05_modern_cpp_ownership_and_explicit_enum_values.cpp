// 对应《A Tour of C++》第 3 版 §19.5（Advice）；原书第 274 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

enum class Mode { read = 1, write = 2 };
int total(std::span<const int> values)
{
    int result = 0;
    for (int value : values) result += value;
    return result;
}
int main()
{
    const std::vector<int> values{1, 2, 3};
    const std::string label = "modern";
    const Mode mode = static_cast<Mode>(1); // 本例已知 1 对应枚举项；cast 不检查任意数值是否符合业务要求。
    const int sum = total(values);
    assert(mode == Mode::read && sum == 6);
    std::cout << label << " sum=" << sum << " mode=" << static_cast<int>(mode) << '\n';
}
