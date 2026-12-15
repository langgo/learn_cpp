#include <iostream>

int main() {
    bool outer = false;
    bool inner = false;
    // 外层分支块在 else 之前已经结束。
    if (outer) {
        if (inner)
            std::cout << "inner\n";
    } else {
        std::cout << "outer fallback\n";
    }
    std::cout << "done\n";
}
