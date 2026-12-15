#include <iostream>
#include <mutex>
#include <stdexcept>

int main() {
    std::once_flag flag;
    int attempts{};
    int value{};
    auto initialize = [&] {
        ++attempts;
        if (attempts == 1)
            throw std::runtime_error("retry");
        value = 42;
    };
    try {
        std::call_once(flag, initialize);
    } catch (const std::exception &error) {
        std::cout << error.what() << "\n";
    }
    std::call_once(flag, initialize); // 第一次异常未完成 flag，这次重试成功。
    std::call_once(flag, initialize); // 成功后不再运行 initialize。
    std::cout << attempts << " " << value << "\n";
}
