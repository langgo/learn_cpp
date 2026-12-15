#include <algorithm>
#include <array>
#include <iostream>

int main() {
    std::array samples{12, 7};
    std::array output{90, 91, 92, 93};
    const auto result = std::ranges::partial_sort_copy(samples, output);
    // 从首项走到本次实际写出的末尾。
    for (auto it = output.begin(); it != result.out; ++it) {
        std::cout << *it << '\n';
    }
}
