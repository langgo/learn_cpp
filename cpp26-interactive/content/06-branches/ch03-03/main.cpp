#include <iostream>

int main() {
    int divisor{0};
    // 左侧检查不通过时，内置逻辑与会跳过除法，避免除零。
    if (divisor != 0 && 12 / divisor > 2) {
        std::cout << "large\n";
    } else {
        std::cout << "skipped\n";
    }
}
