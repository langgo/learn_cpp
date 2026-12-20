#include <iostream>
#include <mutex>
#include <cassert>

int main() {
    std::mutex mutex;
    std::unique_lock<std::mutex> first{mutex};
    // release 解除包装关联，不解锁；真实 mutex 仍由当前线程持有。
    std::mutex *raw = first.release();
    assert(raw == &mutex && first.mutex() == nullptr);
    std::unique_lock<std::mutex> second{*raw, std::adopt_lock};
    std::cout << std::boolalpha << first.owns_lock() << " " << second.owns_lock()
              << "\n";

    // 两种标签的清理都由原持锁线程执行，避免重复锁定或重复解锁。
    if (second.owns_lock()) {
        second.unlock();
    } else {
        raw->unlock();
    }
    std::cout << first.owns_lock() << " " << second.owns_lock() << "\n";
}
