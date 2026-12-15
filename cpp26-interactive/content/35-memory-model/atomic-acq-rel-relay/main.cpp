#include <atomic>
#include <iostream>
#include <thread>

int main() {
    std::atomic<int> phase{0};
    int incoming{};
    int outgoing{};
    int seen{};

    std::thread producer([&] {
        incoming = 42;
        phase.store(1, std::memory_order_release);
    });
    std::thread relay([&] {
        while (phase.load(std::memory_order_relaxed) != 1)
            std::this_thread::yield();
        outgoing = 7;
        // 读取阶段 1 的发布，写入阶段 2 来发布 outgoing。
        phase.exchange(2, std::memory_order_acq_rel);
        seen = incoming;
    });

    while (phase.load(std::memory_order_acquire) != 2)
        std::this_thread::yield();
    const int received = outgoing;
    relay.join();
    producer.join();
    std::cout << seen << ' ' << received << '\n';
}
