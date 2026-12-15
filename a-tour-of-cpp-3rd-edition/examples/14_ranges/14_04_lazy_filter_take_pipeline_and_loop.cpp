/*
文件：examples/14_ranges/14_04_lazy_filter_take_pipeline_and_loop.cpp
示例：惰性筛选管道与提前结束的循环
作用：从输入中找前三个奇数。分别用 filter | take 和手写循环得到 1、3、5，检查两种结果一致。
知识点：
  - filter 在遍历时找匹配值，不先建立筛选后的容器。
  - take(3) 取筛选后的三项，不是只检查原输入的前三项。
  - pipeline 使用 input 的原数据；复制到 selected 后才有独立结果。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §14.4，原书第 188—190 页。
*/

#include <cassert>

import std;

int main()
{
    const std::vector<int> input{1, 2, 3, 4, 5, 6, 7, 8, 0};
    auto odd = [](int value) { return value % 2 != 0; };

    // 先 filter 再 take，取到的是前三个奇数；交换顺序会变成只在前三个输入里筛选。
    auto pipeline = input | std::views::filter(odd) | std::views::take(3);
    std::vector<int> selected;

    // 遍历时才检查奇偶；即使只输出三项，前进迭代器也可能继续找下一项，不能据此固定检查次数。
    for (int value : pipeline) selected.push_back(value);
    std::vector<int> conventional;
    for (int value : input) {
        if (!odd(value)) continue;
        conventional.push_back(value);
        if (conventional.size() == 3) break;
    }

    assert(selected == conventional && selected == std::vector<int>({1, 3, 5}));

    for (std::size_t index = 0; index < selected.size(); ++index)
        std::cout << (index == 0 ? "" : " ") << selected[index];
    std::cout << "\npipeline agrees with loop\n";
}
