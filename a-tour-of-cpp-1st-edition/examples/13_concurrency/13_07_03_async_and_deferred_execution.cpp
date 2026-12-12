// 对应《A Tour of C++》§13.7.3（async()）；原书第 150 页。
// 区分 async 与 deferred 策略，解释分段只读任务与借用迭代器的寿命。

#include <cassert>
#include <cmath>
#include <cstddef>
#include <future>
#include <iostream>
#include <numeric>
#include <vector>

double four_part_sum(const std::vector<double>& values)
{
    // 10000 只是沿用原书的粗略分界，不保证该阈值在任何机器上都能带来性能收益。
    if (values.size() < 10000)
        return std::accumulate(values.begin(), values.end(), 0.0);
    // future 不可复制；容器保存各项任务的独立结果句柄，最后统一收集。
    std::vector<std::future<double>> results;
    for (std::size_t part = 0; part < 4; ++part) {
        // 按半开区间划分四段，每个元素恰好属于一段；这里只读，无须保护元素写入。
        const auto first = values.begin() + static_cast<std::ptrdiff_t>(values.size() * part / 4);
        const auto last = values.begin() + static_cast<std::ptrdiff_t>(values.size() * (part + 1) / 4);
        // 迭代器按值捕获不复制或拥有容器；values 必须活到所有任务结束，且不能使迭代器失效。
        // launch::async 在独立线程执行；默认 async 重载允许 deferred，不能据名称断言并行。
        results.push_back(std::async(std::launch::async, [first, last] {
            return std::accumulate(first, last, 0.0);
        }));
    }
    double total = 0.0;
    // 按提交顺序收集，任务完成顺序可以不同；get 等待结果，并返回值或传播异常。
    // 保存的异步 future 在异常退出时释放最后共享状态也会等待，避免任务继续访问已销毁输入。
    for (auto& result : results) total += result.get();
    return total;
}

int main()
{
    // 临时 vector 活到整个函数调用结束；函数返回前已取得所有异步结果。
    const double sum = four_part_sum(std::vector<double>(10000, 1));
    int calls = 0;
    // deferred 不在此处启动线程；第一次非定时等待会在调用等待的线程中执行任务。
    // 引用捕获的 calls 仍在本作用域，下面 get 在主线程执行任务，不与主线程并发修改它。
    auto delayed = std::async(std::launch::deferred, [&calls] { return ++calls; });
    assert(calls == 0); // 此任务尚未运行，无并发访问 calls。
    // get 触发延迟计算；未调用 get/wait 的延迟任务可能从不执行，定时等待也不触发。
    const int result = delayed.get();
    // 只检查完整分段求和和恰好一次延迟调用，不断言运行时间或线程执行次序。
    assert(std::abs(sum - 10000.0) < 1e-9 && result == 1 && calls == 1);
    static_cast<void>(result); // 关闭断言时，get 调用仍执行且变量无警告。
    std::cout << "sum=" << sum << " deferred calls=" << calls << '\n';
}
