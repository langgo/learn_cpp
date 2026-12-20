#include <iostream>
#include <thread>
#include <atomic>

int main() {
    std::atomic<int> x{0}, y{0};
    int first_seen{}, second_seen{};
    std::jthread first([&] {
        x.store(1, std::memory_order_seq_cst);
        first_seen = y.load(std::memory_order_seq_cst);
    });
    std::jthread second([&] {
        y.store(1, std::memory_order_seq_cst);
        second_seen = x.load(std::memory_order_seq_cst);
    });
    first.join();
    second.join();
    // 不固定哪一个线程先观察一，只打印全序排除双零的性质。
    std::cout << std::boolalpha << (first_seen != 0 || second_seen != 0) << "\n";
}
