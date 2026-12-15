#include <iostream>
#include <atomic>
#include <thread>

int main() {
    alignas(std::atomic_ref<int>::required_alignment) int storage = 0;
    {
        std::atomic_ref<int> reference(storage);
        auto increment = [reference] {
            for (int index = 0; index != 100; ++index)
                reference.fetch_add(1, std::memory_order_relaxed);
        };
        std::jthread first(increment), second(increment);
        first.join();
        second.join();
        std::cout << reference.load(std::memory_order_relaxed) << "\n";
    } // 所有 atomic_ref 对象退出，之后才恢复普通读取。
    std::cout << storage << "\n";
}
