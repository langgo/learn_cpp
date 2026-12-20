#include <iostream>
#include <atomic>
#include <thread>
#include <array>
#include <cstddef>
#include <new>

// 64是本例选择的对齐，不是标准规定的缓存行大小。
struct alignas(64) Counter {
    std::atomic<int> value{0};
};

int main() {
    std::array<Counter, 2> counters{};
    std::jthread first([&] {
        counters[0].value.fetch_add(1, std::memory_order_relaxed);
    });
    std::jthread second([&] {
        counters[1].value.fetch_add(1, std::memory_order_relaxed);
    });
    first.join();
    second.join();
    std::cout << std::boolalpha << (alignof(Counter) >= 64) << " "
              << (sizeof(Counter) % alignof(Counter) == 0) << "\n";
    std::cout << counters[0].value.load() + counters[1].value.load() << "\n";

#ifdef __cpp_lib_hardware_interference_size
    // 两个实现提供的建议值都至少达到 max_align_t 的对齐要求。
    const auto spacing = std::hardware_destructive_interference_size;
    const auto extent = std::hardware_constructive_interference_size;
    std::cout << "interference bounds " << (spacing >= alignof(std::max_align_t)) << ' '
              << (extent >= alignof(std::max_align_t)) << "\n";
#else
    std::cout << "interference sizes unavailable\n";
#endif
}
