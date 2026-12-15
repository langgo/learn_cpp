#include <iostream>

class Counter {
    int value_;

  public:
    Counter() : Counter(3) {
        std::cout << "default body\n";
    }
    // 委托构造只写一个同类构造调用，不再同时列出成员。
    explicit Counter(int value) : value_(value) {
        std::cout << "target\n";
    }
    int value() const {
        return value_;
    }
};

int main() {
    Counter first;
    Counter second{7};
    std::cout << first.value() << " " << second.value() << "\n";
}
