#include <iostream>
#include <utility>

struct Trace {
    int value{7};
    Trace() = default;
    Trace(const Trace &other) : value(other.value) {
        std::cout << "copy\n";
    }
    Trace(Trace &&other) noexcept : value(other.value) {
        std::cout << "move\n";
    }
};

int main() {
    const Trace source;
    // 转换保留const，本例实际选择拷贝构造。
    Trace target = std::move(source);
    std::cout << target.value << "\n";
}
