#include <iostream>

int main() {
    constexpr int stop = 2;
    int command = 2;
    // 标签固定，command 仍可随每次运行变化。
    switch (command) {
    case 1:
        std::cout << "start\n";
        break;
    case stop:
        std::cout << "stop\n";
        break;
    default:
        std::cout << "unknown\n";
    }
}
