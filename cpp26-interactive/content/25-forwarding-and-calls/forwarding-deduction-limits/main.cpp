#include <iostream>
#include <initializer_list>
#include <utility>

void consume(std::initializer_list<int> values) {
    std::cout << "items " << values.size() << '\n';
}

template <class T> void relay(T &&value) {
    // 先成功推导 T，函数体中的 forward 才有可用的类型实参。
    consume(std::forward<T>(value));
}

int main() {
    relay(std::initializer_list<int>{1, 2});
}
