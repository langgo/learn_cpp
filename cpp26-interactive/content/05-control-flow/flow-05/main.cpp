#include <iostream>

int main() {
    // score 同时可用于条件与两个分支，整个 if 之后不可见。
    if (int score{75}; score >= 60) {
        std::cout << "pass: " << score << "\n";
    } else {
        std::cout << "retry: " << score << "\n";
    }
    switch (int command{2}; command) {
    case 2:
        std::cout << "command: " << command << "\n";
        break;
    default:
        std::cout << "other\n";
    }
}
