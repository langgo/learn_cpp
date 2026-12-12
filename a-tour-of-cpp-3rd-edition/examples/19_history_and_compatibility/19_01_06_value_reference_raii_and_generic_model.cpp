// 对应《A Tour of C++》第 3 版 §19.1.6（The C++ Model）；原书第 262 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

template<std::integral T>
constexpr T sum(const std::vector<T>& values)
{
    T total = 0;
    for (T value : values) total += value;
    return total;
}
int main()
{
    std::vector<int> original{1, 2, 3}; // 容器管理存储，离开作用域自动释放。
    auto copy = original; // 值语义：复制为独立对象。
    auto& reference = original; // 引用语义：借用同一个对象。
    reference.push_back(4);
    copy.push_back(10);
    const int first = sum(original);
    const int second = sum(copy);
    assert(first == 10 && second == 16);
    std::cout << "original=" << first << " copy=" << second << '\n';
}
