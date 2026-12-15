#include <iostream>
#include <thread>
#include <stop_token>

int main() {
    int value{};
    std::thread worker([&value] {
        value = 7;
    });
    std::cout << std::boolalpha << worker.joinable() << "\n";
    worker.join(); // 等待线程完成，并使其写入对当前线程可见。
    std::cout << worker.joinable() << " " << value << "\n";
    int second_value{};
    std::jthread managed([&second_value] {
        // 有限任务直接完成；这里没有检查停止令牌。
        second_value = 9;
    });
    const bool requested = managed.request_stop();
    managed.join();
    std::cout << managed.joinable() << " " << requested << " " << second_value << "\n";
}
