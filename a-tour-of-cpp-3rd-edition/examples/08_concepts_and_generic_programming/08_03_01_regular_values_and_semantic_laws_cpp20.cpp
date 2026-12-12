// 对应《A Tour of C++》第三版 §8.3.1，书第 112 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；主题：使用概念。
#include <cassert>
import std;

// 概念表达式用于接口检查；运行时另行检查这次拷贝的值语义。
template<std::regular T>
T copied_value(const T& value) { return value; }

int main()
{
    static_assert(std::regular<std::string>);
    static_assert(std::totally_ordered<std::string>);
    const std::string original = "value";
    auto copy = copied_value(original);
    assert(copy == original);
    copy[0] = 'V';
    assert(original == "value" && copy == "Value");
    std::cout << original << ' ' << copy << '\n';
    std::cout << std::boolalpha << "ordered=" << (copy < original) << '\n';
}
