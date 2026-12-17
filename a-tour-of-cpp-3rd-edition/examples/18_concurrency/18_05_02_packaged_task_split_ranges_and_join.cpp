/*
文件：examples/18_concurrency/18_05_02_packaged_task_split_ranges_and_join.cpp
示例：把求和任务移入线程，分别取回两段和
作用：把整数向量分成两个区间，用 packaged_task 计算各段和，再把两个 future 的结果相加；也检查空输入。
知识点：
  - packaged_task 保存要调用的函数，并把函数结果存入共享状态。
  - 任务对象不能复制，移入线程后由线程保存它。
  - 迭代器使用原容器的元素，任务结束前容器不能销毁；空区间的和等于初值。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.5.2（packaged_task）；原书第 247 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

using Iterator = std::vector<int>::const_iterator;

// 把 [first,last) 中的元素加起来；调用结束前元素必须还在，不能被其他线程修改，每一步的和都不能超出 int 范围。
// last 可以等于 end，但不能读取 *last；没有元素时直接返回 initial。
int sum_range(Iterator first, Iterator last, int initial)
{
    return std::accumulate(first, last, initial);
}

// 直接读取原容器并分段求和；整个调用期间容器不能销毁或被其他线程修改，各段的和及最终和都不能超出 int 范围。
// 正常返回或异常退出时，jthread 析构都会等线程结束；函数退出后没有线程继续使用输入。
int split_sum(const std::vector<int>& values)
{
    // 在 middle 处分成两个不重叠的 [first,last) 区间，覆盖全部元素；空向量也能这样划分。
    const auto middle = values.begin() + static_cast<std::ptrdiff_t>(values.size() / 2);
    std::packaged_task<int(Iterator, Iterator, int)> first_task{sum_range};
    std::packaged_task<int(Iterator, Iterator, int)> second_task{sum_range};
    auto first = first_task.get_future();
    auto second = second_task.get_future();

    // 任务不能复制，move 后由线程保存；即使后续抛异常，jthread 析构也会等线程结束。
    std::jthread worker1{std::move(first_task), values.begin(), middle, 0};
    std::jthread worker2{std::move(second_task), middle, values.end(), 0};

    // 两个 get 分别等各段的和写好；这个加法表达式不保证先调用哪一个 get。
    return first.get() + second.get();
}

int main()
{
    const int total = split_sum({1, 2, 3, 4, 5});
    const int empty = split_sum({});

    assert(total == 15 && empty == 0);

    std::cout << "sum=" << total << " empty=" << empty << '\n';
}
