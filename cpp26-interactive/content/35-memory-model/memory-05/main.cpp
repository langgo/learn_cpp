#include <iostream>
#include <thread>
#include <atomic>

int main() {
    std::atomic<int> count{0};
    auto work = [&] {
        for (int index = 0; index != 100; ++index)
            count.fetch_add(1, std::memory_order_relaxed);
    };
    std::jthread first(work), second(work);
    first.join();
    second.join(); // 任务已完成，读取最终统计值。
    std::cout << count.load(std::memory_order_relaxed) << "\n";
}
