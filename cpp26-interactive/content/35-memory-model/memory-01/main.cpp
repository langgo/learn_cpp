#include <iostream>
#include <thread>
#include <atomic>

int main() {
    volatile int observed{7};
    int snapshot = observed; // 经 volatile 限定的左值读取一次，随后使用普通副本。
    std::atomic<int> count{0};
    std::jthread first([&] {
        count.fetch_add(1);
    });
    std::jthread second([&] {
        count.fetch_add(1);
    });
    first.join();
    second.join();
    std::cout << snapshot << " " << count.load() << "\n";
}
