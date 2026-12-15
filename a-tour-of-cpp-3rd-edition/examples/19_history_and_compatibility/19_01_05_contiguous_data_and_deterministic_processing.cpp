/*
文件：examples/19_history_and_compatibility/19_01_05_contiguous_data_and_deterministic_processing.cpp
示例：用连续容器保存数据，再用算法求和
作用：保存 2、4、6、8，使用 accumulate 求和得到 20，再用 data 核对第三个元素为 6。
知识点：
  - vector 的元素连续放在一起，data 可以访问已有元素。
  - accumulate 从初值开始遍历 [first,last)，不读取 last 指向的位置。
  - 用容器和算法组织计算时，仍可以直接访问底层元素。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.1.5（C++ Use）；原书第 262 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；默认按 C++23 验证。
*/

#include <cassert>

import std;

int main()
{
    // vector 连续保存整数，既能交给算法，也能用 data 读取元素。
    const std::vector<int> samples{2, 4, 6, 8};
    const int total = std::accumulate(samples.begin(), samples.end(), 0);

    // 下标 2 在已有元素范围内，所以能读取；元素连续放置也不允许越界访问。
    assert(total == 20 && samples.data()[2] == 6);

    std::cout << "samples=" << samples.size() << " total=" << total << '\n';
}
