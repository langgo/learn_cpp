#include <iostream>

int make_value() {
    return 42;
}

// 保留外部借用的前提是调用者持有仍存活的对象。
const int &borrow(const int &source) {
    return source;
}

int main() {
    const int source = 7;
    std::cout << make_value() << ' ' << borrow(source) << '\n';
}
