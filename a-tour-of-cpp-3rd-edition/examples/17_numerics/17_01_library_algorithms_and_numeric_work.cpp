// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
// 对应《A Tour of C++》第三版 §17.1；书页 227—228。
// 重点：容器管理数据，数值库计算结果，数值任务可嵌入更大的系统。
#include <cassert>
import std;

int main()
{
    // 标准容器持有测量数据，算法无需了解数据的业务来源。
    const std::vector<double> components{3.0, 4.0};
    // 第二范围与第一范围同长；点积得到长度的平方。
    const double squared_length = std::inner_product(
        components.begin(), components.end(), components.begin(), 0.0);
    const double length = std::sqrt(squared_length);
    // 容差按本例的数值尺度选取，不是通用误差标准。
    assert(std::abs(length - 5.0) < 1e-12);
    std::cout << "components=" << components.size() << " length=" << length << '\n';
}
