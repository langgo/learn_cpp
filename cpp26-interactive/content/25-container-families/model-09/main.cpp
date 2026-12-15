#include <iostream>
#include <utility>
#include <type_traits>
#include <vector>

struct Risky {
    int value;
    explicit Risky(int number) : value(number) {
    }
    Risky(const Risky &) = default;
    Risky(Risky &&other) noexcept(false) : value(other.value) {
        other.value = -1;
    }
};
struct Safe {
    Safe() = default;
    Safe(const Safe &) = default;
    Safe(Safe &&) noexcept = default;
};

int main() {
    Risky source{7};
    // 可复制且移动可能抛出时，返回 const& 以允许保留来源。
    std::cout
        << std::boolalpha
        << std::is_same<decltype(std::move_if_noexcept(source)), const Risky &>::value
        << " "
        << std::is_same<decltype(std::move_if_noexcept(std::declval<Safe &>())),
                        Safe &&>::value
        << "\n";
    std::vector<Risky> values;
    values.reserve(1);
    values.emplace_back(7);
    values.reserve(values.capacity() + 1);
    std::cout << values.size() << " " << values[0].value << "\n";
}
