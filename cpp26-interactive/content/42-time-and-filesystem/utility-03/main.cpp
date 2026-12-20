#include <iostream>
#include <chrono>

int main() {
    using Clock = std::chrono::steady_clock;
    // 用构造的时间点展示规则，不依赖实际耗时或调度。
    Clock::time_point start{};
    auto finish = start + std::chrono::milliseconds{1500};
    auto elapsed = finish - start;
    std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count()
              << "\n";
    std::cout << std::boolalpha << Clock::is_steady << "\n";
    auto earlier = start - std::chrono::milliseconds{1500};
    // 对纪元之前的时间点，截断与向下取整会落在不同的整秒上。
    auto truncated = std::chrono::time_point_cast<std::chrono::seconds>(earlier);
    auto rounded_down = std::chrono::floor<std::chrono::seconds>(earlier);
    std::cout << truncated.time_since_epoch().count() << " "
              << rounded_down.time_since_epoch().count() << "\n";
}
