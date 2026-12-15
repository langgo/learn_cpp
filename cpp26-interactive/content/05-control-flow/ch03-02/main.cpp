#include <iostream>

int main() {
    int score{75};
    // 及格边界包含六十分；两个分支只执行其中一个。
    if (score >= 60) {
        std::cout << "pass\n";
    } else {
        std::cout << "retry\n";
    }
}
