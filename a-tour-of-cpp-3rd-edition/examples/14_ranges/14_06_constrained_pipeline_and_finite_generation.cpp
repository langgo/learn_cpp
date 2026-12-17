/*
文件：examples/14_ranges/14_06_constrained_pipeline_and_finite_generation.cpp
示例：从无界整数范围取得有限奇数前缀
作用：从 1 开始逐个生成整数，找出前三个奇数，输出 1、3、5，并检查相加得到 9。
知识点：
  - iota 访问时生成下一个值，不先把整个递增序列存进容器。
  - filter 找奇数，take 限制最多输出三项；筛选检查次数不一定是三次。
  - for_each 走完这个有限结果范围，lambda 通过引用更新同一个 sum。
背景与标准：
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20。
  对应《A Tour of C++》第三版 §14.6，原书第 194—194 页。
*/

#include <cassert>

import std;

int main()
{
    // take 把结果限制为三项，不限制为找到匹配值要检查多少项；这里很快就能找到三个奇数，不会让 int 溢出。
    auto finite = std::views::iota(1) | std::views::filter([](int value) { return value % 2 != 0; })
                                    | std::views::take(3);
    static_assert(std::ranges::view<decltype(finite)>);
    static_assert(std::ranges::input_range<decltype(finite)>);

    // iota 没有上界，先用 take 限制结果数量，算法才可以走完整个结果范围。
    int sum = 0;

    // 每读到一个奇数就调用一次 lambda；引用捕获让每个值都累加到外面的同一个 sum。
    std::ranges::for_each(finite, [&sum](int value) {
        sum += value;
        std::cout << value << '\n';
    });

    assert(sum == 9);

    std::cout << "sum=" << sum << '\n';
}
