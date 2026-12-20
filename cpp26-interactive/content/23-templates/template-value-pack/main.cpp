#include <iostream>

template <int... Ns> int sum_values() {
    // 与之前的求和一样保留初值 0，因此空包也有结果。
    return (0 + ... + Ns);
}

int main() {
    std::cout << sum_values<2, 3, 5>() << '\n';
    std::cout << sum_values<>() << '\n';
}
