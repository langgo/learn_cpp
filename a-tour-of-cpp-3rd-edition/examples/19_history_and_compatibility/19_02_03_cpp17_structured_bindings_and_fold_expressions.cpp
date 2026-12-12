// 对应《A Tour of C++》第 3 版 §19.2.3（C++17 Language Features）；原书第 264 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；默认按 C++23 验证。

#include <cassert>
import std;

template<class... Values>
constexpr auto sum(Values... values) { return (values + ... + 0); }
struct Result {
    Result() = default;
    Result(const Result&) = delete;
    Result(Result&&) = delete;
    int value = 42;
};
Result make_result() { return Result{}; } // C++17 保证同类型纯右值直接构造结果。
int main()
{
    auto [first, second] = std::pair{2, 3};
    Result result = make_result();
    if (const int total = sum(first, second, 4); total == 9) {
        assert(result.value == 42);
        std::cout << "fold_sum=" << total << " direct_result=" << result.value << '\n';
    } else return 1;
}
