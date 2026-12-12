// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.10；书页 235。
// 重点：范围检查和标准数值设施，浮点误差需要独立的判断依据。
#include <cassert>
import std;

int main()
{
    // 类型别名表达所需范围；还要检查类型能否容纳本例的中间结果。
    using Total = std::int_least64_t;
    static_assert(std::numeric_limits<Total>::max() >= 300, "sum range required");
    const std::vector<Total> samples{100, 100, 100};
    const Total total = std::accumulate(samples.begin(), samples.end(), Total{0});
    // 标准复数库承担模长计算，不自行重写实部、虚部运算。
    const std::complex<double> displacement{3.0, 4.0};
    const double length = std::abs(displacement);
    assert(total == 300 && std::abs(length - 5.0) < 1e-12);
    std::cout << "total=" << total << " magnitude=" << length << '\n';
}
