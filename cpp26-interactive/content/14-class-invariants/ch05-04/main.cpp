#include <iostream>

struct Trace {
    int id;

    explicit Trace(int number) : id(number) {
        std::cout << "created " << id << "\n";
    }
    ~Trace() {
        std::cout << "destroyed " << id << "\n";
    }
};

int main() {
    std::cout << "before\n";
    {
        // 自动局部对象在这里构造，离开这层花括号时析构。
        Trace trace{1};
        std::cout << "inside\n";
    }
    // 内层对象已析构，输出顺序由作用域结构确定。
    std::cout << "after\n";
}
