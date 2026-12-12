// 对应《A Tour of C++》第 3 版 §19.2.1（C++11 Language Features）；原书第 263 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。

#include <cassert>
import std;

template<class... Values>
int sum(Values... values)
{
    int total = 0;
    // C++11 用 initializer_list 展开参数包，尚无 C++17 折叠表达式。
    for (int value : std::initializer_list<int>{values...}) total += value;
    return total;
}
int main()
{
    std::vector<int> values{1, 2, 3};
    auto owner = std::unique_ptr<int>{new int{sum(1, 2, 3)}};
    auto moved = std::move(owner); // 移动所有权；unique_ptr 明确保证源变为空。
    auto multiply = [](int value) { return value * 2; };
    static_assert(sizeof(long long) >= sizeof(int), "integer width ordering");
    assert(!owner && *moved == 6 && multiply(values.back()) == 6);
    std::cout << "sum=" << *moved << " doubled=" << multiply(values.back()) << '\n';
}
