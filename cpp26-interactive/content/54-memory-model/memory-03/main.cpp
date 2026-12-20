#include <iostream>
#include <thread>
#include <atomic>
#include <barrier>

int main() {
    std::atomic<int> count{0};
    std::barrier both_read{2};
    auto split_update = [&] {
        int previous = count.load();
        both_read.arrive_and_wait(); // 确保两个任务都先读到零，再各自写一。
        count.store(previous + 1);
    };
    std::jthread first(split_update);
    std::jthread second;
    try {
        second = std::jthread(split_update);
    } catch (...) {
        both_read.arrive_and_drop();
        throw;
    } // 创建失败也解除已有线程的屏障等待。
    first.join();
    second.join();
    std::cout << count.load() << "\n";
    count.store(0);
    auto indivisible = [&] {
        count.fetch_add(1);
    };
    std::jthread third(indivisible), fourth(indivisible);
    third.join();
    fourth.join();
    std::cout << count.load() << "\n";
}
