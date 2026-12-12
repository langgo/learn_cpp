// 对应《A Tour of C++》第三版 §8.6，书第 117 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：建议。
#include <cassert>
import std;

template<std::regular T>
std::pair<T, T> duplicate(const T& value)
{
    // 具名标准概念表达常规值语义；函数体仍在具体实例化时检查。
    return {value, value};
}

int main()
{
    auto pair = duplicate(std::string{"generic"});
    assert(pair.first == pair.second);
    pair.second = "changed";
    assert(pair.first == "generic");
    std::cout << pair.first << ' ' << pair.second << '\n';
}
