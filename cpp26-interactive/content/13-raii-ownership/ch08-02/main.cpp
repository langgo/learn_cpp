#include <iostream>
#include <memory>

struct Number {
    int value;
    explicit Number(int initial) : value(initial) {
    }
    ~Number() {
        std::cout << "destroyed\n";
    }
};

int main() {
    {
        // 被管对象有析构输出，能观察所有者退出的清理时机。
        auto owner = std::make_unique<Number>(42);
        std::cout << owner->value << "\n";
    }
    std::cout << "after\n";
}
