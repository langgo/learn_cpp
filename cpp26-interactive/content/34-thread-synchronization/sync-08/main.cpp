#include <cassert>
#include <iostream>
#include <thread>
#include <array>
#include <latch>
#include <barrier>

int main() {
    std::array<int, 2> values{};
    std::latch completed{2};
    std::jthread first([&] {
        values[0] = 3;
        completed.count_down();
    });
    std::jthread second([&] {
        values[1] = 4;
        completed.count_down();
    });
    completed.wait(); // 等待倒计数归零之后，普通元素写入才安全可见。
    std::cout << values[0] + values[1] << "\n";
    first.join();
    second.join();
    std::array<int, 2> slots{};
    std::array<int, 2> worker_sums{};
    std::array<int, 2> main_sums{};
    std::barrier phases{2};
    std::jthread participant([&] {
        for (std::size_t round = 0; round < worker_sums.size(); ++round) {
            slots[1] = static_cast<int>(2 * round + 2);
            // 等本轮写完，再读取两个槽位。
            phases.arrive_and_wait();
            worker_sums[round] = slots[0] + slots[1];
            // 等本轮读完，再开始下一轮写入。
            phases.arrive_and_wait();
        }
    });
    for (std::size_t round = 0; round < main_sums.size(); ++round) {
        slots[0] = static_cast<int>(2 * round + 1);
        phases.arrive_and_wait();
        main_sums[round] = slots[0] + slots[1];
        phases.arrive_and_wait();
    }
    participant.join();
    assert(main_sums == worker_sums);
    std::cout << main_sums[0] << ' ' << main_sums[1] << '\n';
}
