#include <iostream>

void report() {
    static int visits;
    extern int shared;
    // visits 跨调用保留，shared 由块外那条定义提供。
    ++visits;
    std::cout << visits << ' ' << shared << '\n';
}

int main() {
    report();
    report();
}

int shared = 7;
