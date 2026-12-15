#include <iostream>
#include <cstddef>
#include <utility>
#include <vector>
#include <limits>
#include <new>

int main() {
    long long requested{};
    if (!(std::cin >> requested) || !std::in_range<std::size_t>(requested)) {
        std::cout << "invalid count\n";
        return 0;
    }
    std::cin >> std::ws;
    if (!std::cin.eof() || std::cin.bad()) {
        std::cout << "invalid count\n";
        return 0;
    }
    // 先证明可表示，才转换；练习预算另限制为最多 1000 个 int。
    auto count = static_cast<std::size_t>(requested);
    std::vector<int> values;
    if (count > 1000 || count > values.max_size() ||
        count > std::numeric_limits<std::size_t>::max() / sizeof(int)) {
        std::cout << "count out of range\n";
        return 0;
    }
    try {
        values.resize(count);
        int sum{};
        for (int value : values) {
            sum += value;
        }
        std::cout << values.size() << " " << sum << "\n";
    } catch (const std::bad_alloc &) {
        std::cout << "allocation failed\n";
    }
}
