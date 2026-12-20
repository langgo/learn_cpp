#include <iostream>

void run() {
    std::cout << "body\n";
    // 实验：把下面的 return; 换成 co_return;，再检查代码。
    return;
}

int main() {
    std::cout << "before\n";
    run();
    std::cout << "after\n";
}
