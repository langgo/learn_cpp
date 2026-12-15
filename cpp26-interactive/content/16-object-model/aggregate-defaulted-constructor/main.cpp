#include <iostream>
#include <type_traits>

struct Sample {
    Sample() = default;
    int value;
};

int main() {
    // 这份类型在 C++17 是聚合，在 C++20 起不再是聚合。
    Sample sample{};
    std::cout << std::boolalpha << std::is_aggregate<Sample>::value << '\n';
    std::cout << sample.value << '\n';
}
