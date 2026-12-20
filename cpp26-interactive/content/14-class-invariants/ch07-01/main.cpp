#include <iostream>

class Counter {
    // 类中这部分默认私有，默认成员初值使计数从零开始。
    int count_{};

  public:
    void increment() {
        ++count_;
    }
    // 读取接口允许只读对象调用，不直接写入计数。
    int value() const {
        return count_;
    }
};

int main() {
    Counter counter;
    counter.increment();
    std::cout << counter.value() << "\n";
}
