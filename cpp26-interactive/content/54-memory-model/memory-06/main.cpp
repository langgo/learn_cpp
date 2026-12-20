#include <iostream>
#include <atomic>

int main() {
    std::atomic<int> value{10};
    int expected = 7;
    bool changed = value.compare_exchange_strong(expected, 9, std::memory_order_relaxed,
                                                 std::memory_order_relaxed);
    std::cout << std::boolalpha << changed << " " << expected << " " << value.load()
              << "\n";
    // 直接使用失败时写回的 expected 计算下次更新。
    while (!value.compare_exchange_weak(
        expected, expected + 1, std::memory_order_relaxed, std::memory_order_relaxed)) {
        // 失败已更新 expected；下一次重新由当前值计算 desired。
    }
    std::cout << value.load() << "\n";
}
