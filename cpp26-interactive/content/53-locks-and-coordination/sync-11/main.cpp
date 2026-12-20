#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <stop_token>

bool wait_with_stop(bool ready) {
    std::mutex mutex;
    std::condition_variable_any changed;
    bool completed = false;
    std::jthread worker;
    {
        // 先持锁提出请求，工作线程随后取得同一把锁进入等待。
        std::lock_guard gate(mutex);
        worker = std::jthread([&](std::stop_token token) {
            std::unique_lock lock(mutex);
            completed = changed.wait(lock, token, [&ready] {
                return ready;
            });
        });
        worker.request_stop();
    }
    worker.join();
    return completed;
}

int main() {
    const bool first_ready = wait_with_stop(false);
    const bool second_ready = wait_with_stop(true);
    std::cout << std::boolalpha << first_ready << " " << second_ready << "\n";
}
