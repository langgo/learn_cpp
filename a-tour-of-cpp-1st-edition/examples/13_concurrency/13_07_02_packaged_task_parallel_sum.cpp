// 对应《A Tour of C++》§13.7.2（packaged_task）；原书第 149 页。
// packaged_task 连接函数与结果共享状态；移动任务，并用守卫补齐原书示例中的线程回收处理。

#include <cassert>
#include <cmath>
#include <cstddef>
#include <future>
#include <iostream>
#include <numeric>
#include <thread>
#include <utility>
#include <vector>

// 守卫借用 thread，离开作用域时等待；future 只管理结果，不能回收显式线程对象。
class JoinThread {
public:
    explicit JoinThread(std::thread& worker) : worker_{worker} {}
    ~JoinThread() { if (worker_.joinable()) worker_.join(); }
    // 每条线程只设置一个回收守卫，并禁止复制，避免重复承担等待责任。
    JoinThread(const JoinThread&) = delete;
    JoinThread& operator=(const JoinThread&) = delete;
private:
    std::thread& worker_;
};

double parallel_sum(const std::vector<double>& values)
{
    // vector 的只读迭代器支持随机访问，两个任务共享输入但都不修改元素。
    using Iterator = std::vector<double>::const_iterator;
    // 模板实参是任务的函数签名；真正的可调用对象由构造实参 sum 提供。
    using Signature = double(Iterator, Iterator);
    // accumulate 使用半开区间和初值 0；空区间不解引用任何元素，结果仍为 0。
    auto sum = [](Iterator first, Iterator last) {
        return std::accumulate(first, last, 0.0);
    };
    // packaged_task 自动把调用的返回值或异常写入共享状态，任务本身不可复制。
    std::packaged_task<Signature> first_task{sum};
    std::packaged_task<Signature> second_task{sum};
    // 先取得对应 future，再把任务句柄移动进线程，接收端继续使用同一共享状态。
    auto first_result = first_task.get_future();
    auto second_result = second_task.get_future();
    // 用迭代器分割而非 &values[0]，空 vector 也可合法构成两个空区间。
    const auto middle = values.begin() + static_cast<std::ptrdiff_t>(values.size() / 2);
    // std::move 允许 thread 构造时移动任务句柄，本身不调用任务；线程随后执行保存的对象。
    std::thread first_worker{std::move(first_task), values.begin(), middle};
    // 立即保护第一条线程；若第二条构造失败，也会先等待第一条结束，避免引用失效。
    JoinThread first_guard{first_worker};
    std::thread second_worker{std::move(second_task), middle, values.end()};
    JoinThread second_guard{second_worker};
    // 显式等待两条线程；输入引用及迭代器所指元素的生命周期覆盖全部任务执行。
    first_worker.join();
    second_worker.join();
    // get 收集值或重新抛出任务异常；不需要额外的结果锁，也不依赖哪项任务先完成。
    return first_result.get() + second_result.get();
}

int main()
{
    const double sum = parallel_sum({1, 2, 3, 4, 5});
    const double empty_sum = parallel_sum({});
    // 同时检查正常区间和空区间，不把原书空向量取首元素的风险带进运行示例。
    assert(std::abs(sum - 15.0) < 1e-12 && std::abs(empty_sum) < 1e-12);
    std::cout << "sum=" << sum << " empty=" << empty_sum << '\n';
}
