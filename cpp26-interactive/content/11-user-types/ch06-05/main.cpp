#include <iostream>

struct Counter {
    int value{};
    // 通过隐式当前对象访问普通成员，各对象保存各自的计数。
    void increment() {
        ++value;
    }
};

int main() {
    Counter first;
    // 默认成员初值使新对象的计数从零开始。
    Counter second;
    first.increment();
    std::cout << first.value << " " << second.value << "\n";
}
