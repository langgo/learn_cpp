/*
文件：examples/17_numerics/17_01_library_algorithms_and_numeric_work.cpp
示例：用内积与平方根计算二维分量的长度
作用：保存 3.0 和 4.0 两个分量，与自身做点积后取平方根，并用本例容差检查长度接近 5。
知识点：
  - 容器保存数据，数值算法用迭代器逐项读取。
  - inner_product 把对应元素相乘再相加，第二组数据的长度不能小于第一组。
  - 浮点检查允许本例大小的误差，不要求完全相等；换一组数据可能要换误差范围。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
  对应《A Tour of C++》第三版 §17.1；书页 227—228。
  重点：容器管理数据，数值库计算结果，数值任务可嵌入更大的系统。
*/

#include <cassert>

import std;

int main()
{
    // vector 保存测量值，算法只读取元素，不需要知道数据从哪里来。
    const std::vector<double> components{3.0, 4.0};

    // 第二范围与第一范围同长；点积得到长度的平方。
    // 从 0.0 开始，中间结果用 double 保存，不会每次都转回整数。
    const double squared_length = std::inner_product(
        components.begin(), components.end(), components.begin(), 0.0);

    // 本例的点积得到一个非负有限数，可以交给实数 sqrt 求平方根。
    const double length = std::sqrt(squared_length);

    // 这里按本例的数据大小选择允许误差，不能直接用于所有计算。
    assert(std::abs(length - 5.0) < 1e-12);

    std::cout << "components=" << components.size() << " length=" << length << '\n';
}
