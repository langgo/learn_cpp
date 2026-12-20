#include <iostream>
#include <thread>
#include <atomic>
#include <array>

int main() {
    std::atomic<int> count{0};
    int previous = count.fetch_add(5, std::memory_order_relaxed); // 返回修改前的值。
    std::cout << previous << " " << count.load() << "\n";
    count.store(0);
    std::array<int, 2> tickets{};
    std::jthread first([&] {
        tickets[0] = count.fetch_add(1, std::memory_order_relaxed);
    });
    std::jthread second([&] {
        tickets[1] = count.fetch_add(1, std::memory_order_relaxed);
    });
    first.join();
    second.join();
    const bool complete_pair =
        (tickets[0] == 0 && tickets[1] == 1) || (tickets[0] == 1 && tickets[1] == 0);
    std::cout << std::boolalpha << complete_pair << " " << count.load() << "\n";
}
