#include <iostream>
#include <ranges>
#include <sstream>

int main() {
    std::istringstream input{"10 20 -1 30"};
    auto values = std::views::istream<int>(input);
    const auto is_reading = [](int value) {
        return value >= 0;
    };
    const bool keep_delimiter = false;
    if (keep_delimiter) {
        // 保留同一输入位置，以便接收触发停止的标记。
        auto it = values.begin();
        const auto end = values.end();
        for (; it != end && is_reading(*it); ++it) {
            std::cout << *it << ' ';
        }
        if (it != end) {
            std::cout << "stop " << *it << ' ';
        }
    } else {
        for (int value : values | std::views::take_while(is_reading)) {
            std::cout << value << ' ';
        }
    }
    int next;
    if (input >> next) {
        std::cout << "next " << next << '\n';
    }
}
