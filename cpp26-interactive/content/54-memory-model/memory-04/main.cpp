#include <iostream>
#include <thread>
#include <atomic>

int main() {
    int payload{};
    std::atomic<bool> ready{false};
    std::thread producer([&] {
        payload = 42;
        ready.store(true, std::memory_order_release);
    });
    while (!ready.load(std::memory_order_acquire))
        std::this_thread::yield();
    std::cout << payload << "\n"; // acquire 读到了唯一 true 发布，普通数据写入已可见。
    producer.join();
}
