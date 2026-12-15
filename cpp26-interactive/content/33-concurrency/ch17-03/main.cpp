#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

void receive_result(bool notified_first) {
    std::mutex mutex;
    std::condition_variable condition;
    bool ready{false};
    int result{};
    std::jthread worker([&] {
        {
            std::lock_guard lock{mutex};
            result = 42;
            ready = true;
        }
        // 状态先在锁内写好；提前通知也不会丢失已满足的条件。
        condition.notify_one();
    });
    if (notified_first) {
        // 明确等生产者通知完毕，再进入等待。
        worker.join();
    }
    int received{};
    bool observed_ready{};
    {
        std::unique_lock lock{mutex};
        condition.wait(lock, [&ready] {
            return ready;
        });
        received = result;
        observed_ready = ready; // wait 返回时仍持锁，谓词状态与结果一起复制。
    }
    std::cout << received << " " << std::boolalpha << observed_ready << "\n";
}

int main() {
    receive_result(false);
    receive_result(true);
}
