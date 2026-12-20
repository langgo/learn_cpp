#include <iostream>

int main() {
    // 两个 auto 独立推导。两个 T 来自同一次类型推导。
    auto separate = [](auto left, auto right) {
        return left + right;
    };
    auto same = []<class T>(T left, T right) {
        return left + right;
    };
    std::cout << separate(1, 2.5) << '\n';
    std::cout << same(1, 2) << '\n';
}
