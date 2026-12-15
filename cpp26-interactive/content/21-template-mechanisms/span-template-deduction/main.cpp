#include <iostream>
#include <span>
#include <vector>

template <class T> T first(std::span<const T> items) {
    return items.front();
}

int main() {
    std::vector<int> readings{7, 9};
    // 显式指定 T 后，动态跨度可以从连续范围隐式构造。
    std::cout << first<int>(readings) << ' ' << first(std::span<const int>{readings})
              << '\n';
}
