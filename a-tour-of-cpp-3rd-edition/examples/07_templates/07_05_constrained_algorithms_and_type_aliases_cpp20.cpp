// 对应《A Tour of C++》第三版 §7.5，书第 102 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：建议。
#include <cassert>
import std;

template<typename T>
using Values = std::vector<T>;

// 接口约束整数领域，谓词按值传入算法。
template<std::integral T>
std::size_t count_positive(const Values<T>& values)
{
    const auto result = std::count_if(values.begin(), values.end(), [](T value) { return value > 0; });
    return static_cast<std::size_t>(result);
}

int main()
{
    Values<int> values{-1, 0, 2, 4};
    const auto result = count_positive(values);
    assert(result == 2);
    std::cout << "positive=" << result << '\n';
}
