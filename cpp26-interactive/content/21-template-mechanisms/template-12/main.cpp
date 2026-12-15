#include <iostream>
#include <concepts>

struct Device {
    int id{};
};
struct BrokenEquality {
    int id{};
    // 故意演示不自反的比较；不交给要求 regular 语义的算法。
    friend bool operator==(const BrokenEquality &, const BrokenEquality &) {
        return false;
    }
};

int main() {
    std::cout << std::boolalpha << std::semiregular<Device> << " "
              << std::regular<Device> << "\n";
    BrokenEquality broken;
    std::cout << std::regular<BrokenEquality> << " " << (broken == broken) << "\n";
    auto next = [count = 0]() mutable {
        return ++count;
    };
    std::cout << std::invocable<decltype(next) &> << " "
              << std::regular_invocable<decltype(next) &> << "\n";
    int first = next();
    int second = next();
    std::cout << first << " " << second << "\n";
}
