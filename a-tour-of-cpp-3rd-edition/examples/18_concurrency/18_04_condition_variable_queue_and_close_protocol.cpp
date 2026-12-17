/*
文件：examples/18_concurrency/18_04_condition_variable_queue_and_close_protocol.cpp
示例：等待消息，关闭后处理完剩余消息
作用：生产者把 1、2、3 放入队列后关闭队列；消费者取出消息并乘二；另测量一次请求休眠 20 毫秒的耗时。
知识点：
  - 等待条件同时检查 closed 和队列；无消息且未关闭时继续等待，避免把虚假唤醒当成有新消息。
  - wait 阻塞时放开锁，返回时重新持锁；队列和 closed 使用同一把锁。
  - 关闭后先处理完队列中已有消息；主线程等消费者结束后才读取 processed。
  - 实际休眠时间受调度影响，不能用耗时断言证明程序正确。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.4（Waiting for Events）；原书第 243 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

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
        // 只有消费者写 processed，主线程等它结束后再读；访问队列和 closed 都先锁住 mutex。
        std::jthread consumer{[&] {
            for (;;) {
                std::unique_lock lock{mutex};

                // 醒来后重新检查是否有消息或已经关闭；关闭后先处理剩下的消息，再退出。
                ready.wait(lock, [&] { return closed || !messages.empty(); });

                // 等待条件已经满足且队列为空，只可能是 closed 为 true；生产者不会再放入消息。
                if (messages.empty()) break;
                const int message = messages.front();
                messages.pop();
                lock.unlock(); // 先放开队列锁，再处理消息，生产者此时仍能入队。

                processed.push_back(message * 2);
            }
        }};

        // 生产者放完所有消息后设置 closed；入队和设置 closed 都先取得同一把锁。
        std::jthread producer{[&] {
            for (int message : {1, 2, 3}) {
                { std::scoped_lock lock{mutex}; messages.push(message); }
                ready.notify_one(); // 可以放开锁后再通知；队列和 closed 的读写仍要加同一把锁。
            }

            { std::scoped_lock lock{mutex}; closed = true; }

            // 通知只让等待者重新检查条件；消息保存在队列里，不保存在通知里。
            ready.notify_one();
        }};
    }

    assert((processed == std::vector<int>{2, 4, 6}));

    // sleep_for 请求休眠这段时间；实际多久后继续执行由调度决定，不能断言耗时精确相等。
    const std::chrono::milliseconds pause{20};
    const auto before = std::chrono::steady_clock::now();
    std::this_thread::sleep_for(pause);
    const auto after = std::chrono::steady_clock::now();
    const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(after - before);

    std::cout << "elapsed_ns=" << elapsed.count() << " requested_pause_ms=" << pause.count() << " processed:";
    for (int value : processed) std::cout << ' ' << value;
    std::cout << '\n';
}
