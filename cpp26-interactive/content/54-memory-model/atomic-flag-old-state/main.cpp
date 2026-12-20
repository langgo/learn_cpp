#include <iostream>
#include <atomic>

int main() {
    // C++20 默认构造明确为 clear；本例只观察标志自身，不发布其他数据。
    std::atomic_flag flag;
    const bool first = flag.test_and_set(std::memory_order_relaxed);
    const bool second = flag.test_and_set(std::memory_order_relaxed);
    // clear 是清除状态，不是根据调用者身份核验使用权。
    flag.clear(std::memory_order_relaxed);
    const bool third = flag.test_and_set(std::memory_order_relaxed);
    std::cout << std::boolalpha << first << " " << second << " " << third << "\n";
}
