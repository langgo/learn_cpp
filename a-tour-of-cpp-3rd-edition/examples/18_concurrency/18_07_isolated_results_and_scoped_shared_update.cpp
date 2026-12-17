/*
文件：examples/18_concurrency/18_07_isolated_results_and_scoped_shared_update.cpp
示例：先取回任务结果，再在锁内修改共享值
作用：先异步得到 42，再让 jthread 在锁内把它加到 total；等线程结束后检查总数，并查看停止令牌是否收到停止请求。
知识点：
  - 任务先通过 future 返回值，减少多个线程同时修改同一数据的必要。
  - scoped_lock 只包住需要保护的共享更新，离开作用域就释放锁。
  - join 后才读取 total；停止令牌为 true 只说明有人请求停止。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.7（Advice）；原书第 253 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

int main()
{
    auto result = std::async(std::launch::async, [] { return 42; });
    const int value = result.get(); // 先取出独立任务返回的 42，再用锁保护后面的 total 更新。
    std::mutex mutex;
    int total = 0;
    {
        std::jthread worker{[&] {
            std::scoped_lock lock{mutex};
            total += value;
        }};
    }

    // worker 线程已结束，total 不再被它修改，现在才直接读取。
    assert(total == 42);

    std::stop_source source;
    const bool requested = source.request_stop();

    // 令牌只报告有人请求停止；本例没有把令牌交给任务，因此并没有取消任何计算。
    const bool observed = source.get_token().stop_requested();

    assert(requested && observed);

    std::cout << "total=" << total << " stop=" << std::boolalpha << observed << '\n';
}
