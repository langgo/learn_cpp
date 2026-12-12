// 对应《A Tour of C++》§12.1（Introduction）；原书第 133 页。
// 重点：把数值算法与数学函数组合起来，明确输入类型和浮点误差检查。

#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <vector>

int main()
{
    // 容器保存向量分量，数值计算可嵌入更大的程序。
    const std::vector<double> readings{3.0, 4.0};
    // 向量与自身的内积得到长度的平方；0.0 选择 double，两输入范围同长。
    const double squared_length = std::inner_product(readings.begin(), readings.end(), readings.begin(), 0.0);
    // 平方和非负，满足实数 sqrt 定义域。
    const double length = std::sqrt(squared_length);
    // 用适合本例尺度的绝对容差，避免浮点精确相等断言。
    assert(std::abs(length - 5.0) < 1e-12);
    std::cout << "length=" << length << '\n';
}
