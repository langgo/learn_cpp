// 对应《A Tour of C++》§13.1（Introduction）；原书第 141 页。
// 用独立任务理解并发：输入按值传递，结果通过 future 收集。

#include <cassert>
#include <future>
#include <iostream>
#include <numeric>
#include <vector>

int main()
{
    // 输入在主线程中保持只读，普通求和可与另一个独立计算同时推进。
    const std::vector<int> values{1, 2, 3, 4};
    // launch::async 明确要求独立线程执行；默认策略还允许 deferred，不能默认一定并行。
    // [values] 保存容器副本，任务不会引用主线程容器的可变状态。
    auto squares = std::async(std::launch::async, [values] {
        // 累加器只属于这个任务，不与主线程的 sum 共享。
        int total = 0;
        for (int value : values) total += value * value;
        return total;
    });
    const int sum = std::accumulate(values.begin(), values.end(), 0);
    // get 等待结果就绪并传回值，也会重新抛出任务异常；共享状态负责同步结果传递。
    const int square_sum = squares.get();
    // 只验证两项计算的结果，不用运行时间或调度先后来推断性能收益。
    assert(sum == 10 && square_sum == 30);
    std::cout << "sum=" << sum << " squares=" << square_sum << '\n';
}
