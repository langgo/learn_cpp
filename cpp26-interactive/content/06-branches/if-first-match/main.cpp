#include <iostream>

int main() {
    int value = 10;
    // 一条分支链只采用先匹配的分支。
    if (value % 2 == 0)
        std::cout << "chain: even\n";
    else if (value >= 10)
        std::cout << "chain: at least ten\n";

    if (value % 2 == 0)
        std::cout << "separate: even\n";
    if (value >= 10)
        std::cout << "separate: at least ten\n";
}
