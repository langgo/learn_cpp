#include <cstddef>
#include <iostream>
#include <valarray>

int main() {
    std::valarray<int> samples{10, 20, 30, 40, 50, 60};
    // 跨步下标返回可写代理。
    auto selection = samples[std::slice(1, 2, 3)];
    selection = 99;
    for (std::size_t i = 0; i < samples.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << samples[i];
    }
    std::cout << '\n';
}
