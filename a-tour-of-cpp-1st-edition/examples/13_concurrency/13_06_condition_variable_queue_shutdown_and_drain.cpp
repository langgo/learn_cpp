// 对应《A Tour of C++》§13.6（Waiting for Events）；原书第 146 页。
// 用谓词等待、结束标志和排空协议组织生产者/消费者；时间示例只换算单位。

#include <cassert>
#include <chrono>
#include <condition_variable>
#include <initializer_list>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

int main()
{
    // 队列与 done 共用 queue_mutex；total 仅由消费者累加，主线程等 join 后再读。
    std::queue<int> messages;
    std::mutex queue_mutex;
    std::condition_variable changed;
    bool done = false;
    int total = 0;
    // 引用捕获不延长对象寿命；队列、锁、条件变量和结果都保留到消费者 join 完成。
    std::thread consumer{[&] {
        for (;;) {
            std::unique_lock<std::mutex> lock{queue_mutex};
            // wait 等待时原子地释放锁并进入等待，返回前重新获取锁。
            // 谓词在持锁时检查，并自动重复检查以处理虚假唤醒；通知本身不等于条件已成立。
            changed.wait(lock, [&] { return done || !messages.empty(); });
            // 队列空且谓词成立只可能是 done；done 为真但仍有消息时继续处理，直到排空。
            if (messages.empty()) break; // 谓词保证此时 done 为真。
            // 持锁完成队首读取与出队，再使用消息副本处理，避免队列元素生命周期问题。
            const int message = messages.front();
            messages.pop();
            // 处理本地消息时不占用队列锁，让生产者或其他消费者能够访问队列。
            lock.unlock();
            total += message;
        }
    }};
    // 主线程充当生产者；只在持锁时修改队列和结束标志。
    try {
        std::lock_guard<std::mutex> lock{queue_mutex};
        for (int value : {1, 2, 3}) messages.push(value);
        // 正常结束标志也在同一把锁内更新；已入队消息随后仍需处理。
        done = true;
    } catch (...) {
        // 入队可能抛异常；原 lock_guard 已释放锁，再设置结束条件，避免消费者永久等待。
        {
            std::lock_guard<std::mutex> lock{queue_mutex};
            done = true;
        }
        // 即使只入队了一部分消息，也要通知停止、等待排空，再把生产者异常向外传播。
        changed.notify_one();
        consumer.join();
        throw;
    }
    // 更新状态后通知；通知前后消费者都会在同一互斥量下检查谓词，不依靠通知次数记录消息。
    changed.notify_one();
    // 成功 join 保证消费者写 total 的动作先行发生于主线程之后的断言与输出。
    consumer.join();
    // 确定的 20 毫秒到纳秒换算，不调用 sleep，也不把实测耗时当作同步或精确断言。
    const auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::milliseconds{20}).count();
    assert(total == 6 && nanoseconds == 20000000);
    std::cout << "messages sum=" << total << '\n';
    std::cout << "20 ms=" << nanoseconds << " ns\n";
}
