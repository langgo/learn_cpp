#include <iostream>

int main() {
    int attempts{0};
    const bool retry{false};
    do {
        // 先执行主体，随后才检查 retry。
        ++attempts;
        std::cout << "attempt: " << attempts << "\n";
    } while (retry && attempts < 3);
    std::cout << "done: " << attempts << "\n";
}
