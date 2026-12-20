#include <iostream>

bool in_range(int value, int minimum, int maximum) {
    return value >= minimum && value <= maximum;
}

int main() {
    int count{};
    if (!(std::cin >> count) || !in_range(count, 0, 8)) {
        std::cout << "invalid input\n";
        return 0;
    }
    int sum{};
    int maximum{};
    for (int index = 0; index < count; ++index) {
        int value{};
        if (!(std::cin >> value) || !in_range(value, -100, 100)) {
            std::cout << "invalid input\n";
            return 0;
        }
        // 最多八项，每项绝对值不超过一百。
        sum += value;
        if (index == 0 || value > maximum) {
            maximum = value;
        }
    }
    // 读完规定数量后，尾部只允许空白。
    std::cin >> std::ws;
    if (!std::cin.eof()) {
        std::cout << "invalid input\n";
        return 0;
    }
    std::cout << "count=" << count << " sum=" << sum << " max=";
    if (count == 0) {
        std::cout << "none\n";
    } else {
        std::cout << maximum << "\n";
    }
}
