#include <iostream>
#include <thread>
#include <mutex>

int main() {
    int count{};
    std::mutex mutex;
    auto work = [&count, &mutex] {
        for (int i = 0; i < 1000; ++i) {
            // 两个线程使用同一把锁；每轮结束自动解锁。
            std::lock_guard<std::mutex> lock{mutex};
            ++count;
        }
    };
    {
        std::jthread first{work};
        std::jthread second{work};
    }
    // 双方都已结束，最终计数不依赖线程执行顺序。
    std::cout << count << "\n";
}
