// 对应《A Tour of C++》第 3 版 §18.4（Waiting for Events）；原书第 243 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

int main()
{
    std::queue<int> messages;
    std::mutex mutex;
    std::condition_variable ready;
    bool closed = false;
    std::vector<int> processed;
    {
        std::jthread consumer{[&] {
            for (;;) {
                std::unique_lock lock{mutex};
                // 谓词处理虚假唤醒；关闭后仍先处理队列中的消息。
                ready.wait(lock, [&] { return closed || !messages.empty(); });
                if (messages.empty()) break;
                const int message = messages.front();
                messages.pop();
                lock.unlock(); // 处理消息不占用队列锁。
                processed.push_back(message * 2);
            }
        }};
        std::jthread producer{[&] {
            for (int message : {1, 2, 3}) {
                { std::scoped_lock lock{mutex}; messages.push(message); }
                ready.notify_one(); // 通知可以在锁外进行；状态受同一把锁保护。
            }
            { std::scoped_lock lock{mutex}; closed = true; }
            ready.notify_one();
        }};
    }
    assert((processed == std::vector<int>{2, 4, 6}));
    // sleep_for 表达等待时长；实际耗时受调度影响，不能用于正确性断言。
    const std::chrono::milliseconds pause{20};
    const auto before = std::chrono::steady_clock::now();
    std::this_thread::sleep_for(pause);
    const auto after = std::chrono::steady_clock::now();
    const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(after - before);
    std::cout << "elapsed_ns=" << elapsed.count() << " requested_pause_ms=" << pause.count() << " processed:";
    for (int value : processed) std::cout << ' ' << value;
    std::cout << '\n';
}
