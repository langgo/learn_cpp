#include <future>
#include <iostream>
#include <stdexcept>

int main() {
    auto result = std::async(std::launch::async, []() -> int {
        throw std::invalid_argument{"bad input"};
    });
    try {
        static_cast<void>(result.get());
    } catch (const std::invalid_argument &error) {
        std::cout << error.what() << '\n';
    }
    // 第一次 get 已消费共享状态；只查询状态，不再次违反 get 的前置条件。
    std::cout << std::boolalpha << "valid " << result.valid() << '\n';
}
