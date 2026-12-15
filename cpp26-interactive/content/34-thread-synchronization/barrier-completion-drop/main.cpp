#include <iostream>
#include <array>
#include <barrier>
#include <thread>

int main() {
    // 完成函数在本阶段全部到达后读槽位，放行后才开始下一轮写入。
    constexpr bool drop_first = false;
    std::array<int, 2> slots{};
    int total = 0;
    std::barrier phases{2, [&]() noexcept {
                            total += slots[0] + slots[1];
                        }};

    std::jthread first([&] {
        slots[0] = 1;
        if (drop_first) {
            phases.arrive_and_drop();
            return;
        }
        phases.arrive_and_wait();
        slots[0] = 3;
        phases.arrive_and_wait();
    });
    std::jthread second([&] {
        slots[1] = 2;
        phases.arrive_and_wait();
        slots[1] = 4;
        phases.arrive_and_wait();
    });

    first.join();
    second.join();
    std::cout << "total " << total << "\n";
}
