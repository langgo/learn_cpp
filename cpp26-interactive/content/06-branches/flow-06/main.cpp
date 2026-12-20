#include <iostream>

int main() {
    int command{1};
    switch (command) {
    case 1: {
        // 块限制局部对象的作用域，其他 case 不会跳入其中。
        const char text[]{"open"};
        std::cout << text << "\n";
        break;
    }
    case 2: {
        const char text[]{"close"};
        std::cout << text << "\n";
        break;
    }
    default:
        std::cout << "unknown\n";
    }
}
