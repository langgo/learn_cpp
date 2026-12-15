/*
文件：examples/18_concurrency/18_05_03_async_partitioning_and_launch_policies.cpp
示例：按输入大小求和，比较两种启动策略
作用：小输入直接求和，大输入分四段交给 async；另检查 deferred 状态，再调用 get 执行延迟任务。
知识点：
  - 四个区间覆盖全部元素，包括除以四后的剩余元素；任务只读输入。
  - launch::async 在另一线程执行，但四段谁先完成没有保证。
  - launch::deferred 不立即计算；本例调用 get 时才在调用者线程执行。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.5.3（async()）；原书第 247 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。
*/

#include <cassert>

import std;

using Iterator = std::vector<int>::const_iterator;

// 传入有效的 [first,last) 区间；元素必须还在且不被其他线程修改，每一步和不能超出 int 范围；空区间返回 0。
int sum_range(Iterator first, Iterator last)
{
    return std::accumulate(first, last, 0);
}

// 只读原来的 values，不复制容器；整个调用期间容器必须还在，其他线程不能修改它。
// 返回前取出各段和；任务失败时 get 把异常继续交给调用者，每一步相加都不能超出 int 范围。
int partition_sum(const std::vector<int>& values)
{
    // 元素少时直接求和；10,000 是本例选的阈值，标准没有保证超过它就更快。
    if (values.size() < 10'000) return sum_range(values.begin(), values.end());
    const auto size = static_cast<std::ptrdiff_t>(values.size());
    const auto first = values.begin();

    // launch::async 要求另一个线程执行；四个任务各读一段，期间不修改输入。
    auto part1 = std::async(std::launch::async, sum_range, first, first + size / 4);
    auto part2 = std::async(std::launch::async, sum_range, first + size / 4, first + size / 2);
    auto part3 = std::async(std::launch::async, sum_range, first + size / 2, first + size * 3 / 4);
    auto part4 = std::async(std::launch::async, sum_range, first + size * 3 / 4, values.end());

    // 每个 get 等到对应的部分和写好；加法表达式不保证按 part1 到 part4 的顺序调用它们。
    return part1.get() + part2.get() + part3.get() + part4.get();
}

int main()
{
    const int small = partition_sum({1, 2, 3});
    const int large = partition_sum(std::vector<int>(10'003, 1));

    // deferred 任务等 get 时才在当前线程计算；async 的默认策略也可能选择这种做法。
    auto deferred = std::async(std::launch::deferred, [] { return 7; });

    // wait_for 只报告任务还在 deferred 状态，不会启动这次计算。
    const bool pending = deferred.wait_for(std::chrono::seconds{0}) == std::future_status::deferred;
    const int later = deferred.get();

    assert(small == 6 && large == 10'003 && pending && later == 7);

    std::cout << "small=" << small << " large=" << large << " deferred=" << later << '\n';
}
