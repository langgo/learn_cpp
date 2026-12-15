#include <iostream>

struct Counter {
    int value;
    auto borrow() const {
        return [this] {
            return value;
        };
    }
    // 捕获当前对象副本，不再通过原对象的 this 读取整数。
    auto snapshot() const {
        return [*this] {
            return value;
        };
    }
};

int main() {
    Counter live{3};
    auto borrowed = live.borrow();
    auto saved = live.snapshot();
    live.value = 8;
    std::cout << borrowed() << " " << saved() << "\n";
    auto durable = [] {
        Counter local{7};
        return local.snapshot();
    }();
    std::cout << durable() << "\n";
}
