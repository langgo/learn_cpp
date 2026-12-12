// 对应《A Tour of C++》第三版 §8.5，书第 117 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：模板编译模型。
#include <cassert>
import std;

// 模板定义在实例化前可见；每个类型单独检查所使用的加法。
template<typename T>
constexpr T doubled(T value) { return value + value; }

constexpr int compile_time_sum(int count)
{
    int result = 0;
    for (int value = 1; value <= count; ++value) result += value;
    return result;
}

template<std::integral T>
constexpr T constrained_doubled(T value) { return value + value; }

int main()
{
    constexpr auto result = compile_time_sum(4);
    static_assert(result == 10);
    static_assert(constrained_doubled(3) == 6);
    const auto text = doubled(std::string{"type"});
    assert(text == "typetype");
    std::cout << "constexpr=" << result << " text=" << text << '\n';
}
