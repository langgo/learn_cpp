#include <iostream>
#include <thread>
#include <mutex>
#include <shared_mutex>

int main() {
    std::shared_mutex mutex;
    int value = 5;
    int observed{};
    std::jthread reader([&] {
        std::shared_lock lock(mutex);
        observed = value; // 被保护的 value 只读，observed 由此线程单独写。
    });
    std::jthread writer([&] {
        std::unique_lock lock(mutex);
        value = 9;
    });
    reader.join();
    writer.join();
    std::shared_lock lock(mutex);
    std::cout << value << " " << std::boolalpha << (observed == 5 || observed == 9)
              << "\n";
}
