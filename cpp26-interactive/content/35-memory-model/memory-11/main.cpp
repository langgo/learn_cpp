#include <iostream>
#include <thread>
#include <atomic>

void receive(bool published_first) {
    int payload{};
    std::atomic<int> phase{0};
    std::jthread producer([&] {
        payload = 42;
        phase.store(1, std::memory_order_release);
        phase.notify_one(); // 只通知，真正改变状态的是之前的 store。
    });
    if (published_first) {
        // 等生产者发完通知，再检查持久的状态变化。
        producer.join();
    }
    phase.wait(0, std::memory_order_acquire); // 返回时已观察到不同于零的发布值。
    std::cout << payload << " " << phase.load(std::memory_order_relaxed) << "\n";
}

int main() {
    receive(false);
    receive(true);
}
