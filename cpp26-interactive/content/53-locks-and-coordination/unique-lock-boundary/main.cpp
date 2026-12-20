#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main() {
    std::vector<int> jobs{3};
    std::mutex mutex;
    int result{};
    std::thread worker{[&] {
        int job{};
        {
            std::unique_lock lock{mutex};
            job = jobs.back();
            jobs.pop_back();
            // 共享状态已提取完成，后续纯计算不再持锁。
            lock.unlock();
        }
        result = job * 2;
    }};
    worker.join();
    std::cout << jobs.size() << ' ' << result << '\n';
}
