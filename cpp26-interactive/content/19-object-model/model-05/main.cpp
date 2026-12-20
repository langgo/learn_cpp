#include <iostream>
#include <utility>

struct Trace {
    int value{0};
    Trace() {
        std::cout << "default\n";
    }
    ~Trace() {
        std::cout << "destroy\n";
    }
    Trace(const Trace &other) : value(other.value) {
        std::cout << "copy construct\n";
    }
    Trace(Trace &&other) noexcept : value(other.value) {
        other.value = -1;
        std::cout << "move construct\n";
    }
    Trace &operator=(const Trace &other) {
        value = other.value;
        std::cout << "copy assign\n";
        return *this;
    }
    Trace &operator=(Trace &&other) noexcept {
        if (this != &other) {
            value = other.value;
            other.value = -1;
        }
        std::cout << "move assign\n";
        return *this;
    }
};

int main() {
    Trace first;
    first.value = 7;
    // 等号出现在变量定义中仍是初始化，不是赋值。
    Trace second = first;
    Trace third = std::move(second);
    second = first;
    third = std::move(second);
    std::cout << first.value << " " << second.value << " " << third.value << "\n";
}
