#include <iostream>
#include <type_traits>

template <class T> char choose(T, T) {
    return 'A';
}

// 只由第一个参数推导 T，再检查第二个参数能否转换。
template <class T> char choose(T, std::type_identity_t<T> *) {
    return 'B';
}

char choose(...) {
    return 'C';
}

int main() {
    int n = 0;
    const int c = 0;
    std::cout << choose(n, c) << '\n';
    std::cout << choose(n, &n) << '\n';
    std::cout << choose(n, &c) << '\n';
    std::cout << choose(n, nullptr) << '\n';
}
