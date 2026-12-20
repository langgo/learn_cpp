#include <cmath>
#include <iostream>
#include <random>

int main() {
    // 复制引擎会复制当前位置的内部状态，后续序列因而保持一致。
    std::mt19937 engine{42};
    const auto first = engine();
    engine();
    auto copied = engine;
    bool same_tail = true;
    for (int index = 0; index < 3; ++index) {
        same_tail = same_tail && engine() == copied();
    }
    std::mt19937 replay{42};
    std::cout << std::boolalpha << same_tail << ' ' << (first == replay()) << '\n';
}
