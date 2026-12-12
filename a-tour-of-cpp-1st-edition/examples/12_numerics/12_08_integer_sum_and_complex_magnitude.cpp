// 对应《A Tour of C++》§12.8（Advice）；原书第 138 页。
// 重点：把范围检查、标准数值算法和复数运算结合起来，分别选择整数与浮点断言。

#include <cassert>
#include <cmath>
#include <complex>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

int main()
{
    // 本例范围足以容纳小整数之和，不保证任意长度求和安全。
    static_assert(std::numeric_limits<int>::max() >= 100, "sum must fit");
    // 容器管理资源，算法表达归约。
    const std::vector<int> values{1, 2, 3};
    // int 初值匹配元素，本例和为 6，无溢出。
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    // complex 保存实部与虚部，使用标准复数运算。
    const std::complex<double> point{3.0, 4.0};
    // abs 返回 double 模长，不是逐成员绝对值。
    const double length = std::abs(point);
    // 整数精确检查，浮点容差须结合问题尺度。
    assert(sum == 6 && std::abs(length - 5.0) < 1e-12);
    std::cout << "sum=" << sum << " magnitude=" << length << '\n';
}
