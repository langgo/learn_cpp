// 对应《A Tour of C++》第 3 版 §18.5.3（async()）；原书第 247 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。

#include <cassert>
import std;

using Iterator = std::vector<int>::const_iterator;
int sum_range(Iterator first, Iterator last)
{
    return std::accumulate(first, last, 0);
}
int partition_sum(const std::vector<int>& values)
{
    if (values.size() < 10'000) return sum_range(values.begin(), values.end());
    const auto size = static_cast<std::ptrdiff_t>(values.size());
    const auto first = values.begin();
    // 明确要求异步执行；四个任务只读各自范围，不访问共享可变状态。
    auto part1 = std::async(std::launch::async, sum_range, first, first + size / 4);
    auto part2 = std::async(std::launch::async, sum_range, first + size / 4, first + size / 2);
    auto part3 = std::async(std::launch::async, sum_range, first + size / 2, first + size * 3 / 4);
    auto part4 = std::async(std::launch::async, sum_range, first + size * 3 / 4, values.end());
    return part1.get() + part2.get() + part3.get() + part4.get();
}
int main()
{
    const int small = partition_sum({1, 2, 3});
    const int large = partition_sum(std::vector<int>(10'003, 1));
    // 调用 get 时，deferred 策略在调用线程执行任务；默认策略不保证并行。
    auto deferred = std::async(std::launch::deferred, [] { return 7; });
    const bool pending = deferred.wait_for(std::chrono::seconds{0}) == std::future_status::deferred;
    const int later = deferred.get();
    assert(small == 6 && large == 10'003 && pending && later == 7);
    std::cout << "small=" << small << " large=" << large << " deferred=" << later << '\n';
}
