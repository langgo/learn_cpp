#include <iostream>
#include <ranges>
#include <sstream>

int main() {
    std::istringstream input{"1 2 3"};
    // 流视图消费同一个输入位置，第一次遍历后不能从头重新读取。
    auto numbers = std::ranges::istream_view<int>(input);
    std::cout << "first:";
    for (int value : numbers) {
        std::cout << ' ' << value;
    }
    std::cout << "\nsecond:";
    int count{0};
    for (int value : numbers) {
        static_cast<void>(value);
        ++count;
    }
    std::cout << ' ' << count << '\n';
}
