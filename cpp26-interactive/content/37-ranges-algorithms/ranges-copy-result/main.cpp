#include <algorithm>
#include <array>
#include <iostream>

int main() {
    std::array<int, 3> source{1, 2, 3};
    std::array<int, 5> target{};
    auto result = std::ranges::copy(source, target.begin());
    std::cout << std::boolalpha << (result.in == source.end()) << ' '
              << (result.out - target.begin()) << '\n';
    // 输出范围已经预先准备五项，算法只写入其中前三项。
    for (int value : target) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}
