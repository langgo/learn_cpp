#include <atomic>
#include <iostream>
#include <thread>

int main() {
    int summary = 0;
    std::atomic<int> ready{0};
    std::thread producer([&] {
        summary = 19;
        std::atomic_thread_fence(std::memory_order_release);
        ready.store(1, std::memory_order_relaxed);
    });

    // 栅栏要排在读到发布值的这次原子读之后。
    while (ready.load(std::memory_order_relaxed) == 0) {
    }
    std::atomic_thread_fence(std::memory_order_acquire);
    std::cout << summary << '\n';
    producer.join();
}
