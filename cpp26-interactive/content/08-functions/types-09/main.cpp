#include <iostream>

void announce(int count) {
    if (count == 0) {
        // void 函数使用无值 return 提前结束调用。
        std::cout << "empty\n";
        return;
    }
    std::cout << "items: " << count << "\n";
}

int main() {
    announce(0);
    announce(2);
    // 调用有副作用，但没有可赋给整数变量的返回值。
    std::cout << "done\n";
}
