// 对应《A Tour of C++》§11.2（Resource Management）；原书第 117 页。
// 重点：用局部锁对象的生命周期表达资源获取与释放，检查异常清理。

#include <cassert>
#include <iostream>
#include <mutex>
#include <stdexcept>

int main()
{
    // mutex 先构造，在锁对象析构时仍然存活。
    std::mutex mutex;
    int value = 0;
    try {
        // 成功取得互斥量后，才执行受保护的操作。
        std::unique_lock<std::mutex> lock{mutex};
        ++value;
        // 异常引发栈展开时，lock 析构并释放互斥量。
        throw std::runtime_error{"stop"};
    } catch (const std::runtime_error&) {
        std::cout << "exception caught\n";
    }
    // 释放锁不撤销 ++value，此时 value 为 1。
    // 前一个锁已释放，可以再次加锁。
    std::unique_lock<std::mutex> lock{mutex};
    ++value;
    // 检查锁所有权及修改后的值。
    assert(lock.owns_lock() && value == 2);
    std::cout << "value=" << value << '\n';
}
