#include <array>
#include <concepts>
#include <cstddef>
#include <iostream>
#include <span>

template <class T>
concept StatInteger = std::integral<T> && !std::same_as<T, bool>;
struct Stats {
    std::size_t count;
    long long sum;
};
template <StatInteger T> Stats summarize(std::span<const T> values) {
    // 调用者保证最多八项，每项在 -100 到 100 之间。
    long long sum{};
    for (T value : values)
        sum += static_cast<long long>(value);
    return Stats{values.size(), sum};
}

int main() {
    std::array<int, 8> wide{};
    std::array<short, 8> narrow{};
    long long count{};
    if (!(std::cin >> count) || count < 0 ||
        count > static_cast<long long>(wide.size())) {
        std::cout << "invalid input\n";
        return 0;
    }
    const auto size = static_cast<std::size_t>(count);
    for (std::size_t index = 0; index < size; ++index) {
        long long candidate{};
        if (!(std::cin >> candidate) || candidate < -100 || candidate > 100) {
            std::cout << "invalid input\n";
            return 0;
        }
        // 范围检查确保该值可以用 int 和 short 表示。
        wide[index] = static_cast<int>(candidate);
        narrow[index] = static_cast<short>(candidate);
    }
    std::cin >> std::ws;
    if (!std::cin.eof()) {
        std::cout << "invalid input\n";
        return 0;
    }
    auto wide_result = summarize(std::span<const int>(wide.data(), size));
    auto narrow_result = summarize(std::span<const short>(narrow.data(), size));
    std::cout << "int count=" << wide_result.count << " sum=" << wide_result.sum
              << "\n";
    std::cout << "short count=" << narrow_result.count << " sum=" << narrow_result.sum
              << "\n";
}
