#include <algorithm>
#include <array>
#include <iostream>

int main() {
    std::array tasks{41, 42, 51, 52, 53};
    // 已完成的前两项移到末尾；新顺序中两组内部次序不变。
    auto finished = std::ranges::rotate(tasks, tasks.begin() + 2);
    std::cout << "pending " << finished.begin() - tasks.begin() << '\n';
    std::cout << "finished";
    for (int id : finished) {
        std::cout << ' ' << id;
    }
    std::cout << '\n';
}
