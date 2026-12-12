// 对应《A Tour of C++》第三版 §7.3.1，书第 93 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：函数模板。
#include <cassert>
import std;

// 初值同时指定累加器类型和起始值；序列只需支持这里的遍历。
template<typename Sequence, typename Value>
Value sum(const Sequence& sequence, Value result)
{
    for (const auto& value : sequence) result += value;
    return result;
}

int main()
{
    std::vector<int> integers{1, 2, 3};
    std::list<double> reals{1.5, 2.5};
    std::vector<std::complex<double>> complex_values{{1, 2}, {3, 4}};
    const int integer_sum = sum(integers, 0);
    const double wider_sum = sum(integers, 0.0);
    const double real_sum = sum(reals, 0.0);
    const auto complex_sum = sum(complex_values, std::complex<double>{});
    assert(integer_sum == 6);
    // 只断言整数性质；浮点结果作为本次运行输出核对。
    std::cout << integer_sum << ' ' << wider_sum << ' ' << real_sum << ' ' << complex_sum << '\n';
}
