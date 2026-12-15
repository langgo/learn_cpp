#include <iostream>

int main() {
    int next{0};
    while (next < 5) {
        // 先取得本轮值并推进，即使后面 continue 也不会卡住。
        int current = next++;
        if (current % 2 == 0) {
            continue;
        }
        std::cout << "odd: " << current << "\n";
    }
    std::cout << "next: " << next << "\n";
}
