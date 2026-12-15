#include <iostream>
#include <mutex>
#include <utility>

int main() {
    std::mutex left, right;
    std::unique_lock<std::mutex> first(left);
    std::unique_lock<std::mutex> second(right);
    // 赋值先释放目标旧锁，再接管来源关联和状态。
    second = std::move(first);
    std::cout << std::boolalpha << first.owns_lock() << ' '
              << (first.mutex() == nullptr) << ' ' << (second.mutex() == &left) << ' '
              << second.owns_lock() << '\n';
    if (second.owns_lock()) {
        second.unlock();
    }
    std::cout << second.owns_lock() << ' ' << (second.mutex() == &left) << '\n';
}
