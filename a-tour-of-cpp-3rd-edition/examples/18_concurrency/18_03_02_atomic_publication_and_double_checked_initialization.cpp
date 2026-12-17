/*
文件：examples/18_concurrency/18_03_02_atomic_publication_and_double_checked_initialization.cpp
示例：初始化一次，再用原子标记通知其他线程
作用：两个 jthread 调用同一 get 接口；用锁只初始化一次，返回 42，再等线程结束后检查初始化次数。
知识点：
  - 先写数据，再用 release 存入 true；读到该 true 的 acquire 操作能看到前面的写入。
  - 锁内再次检查标记，防止重复初始化；加锁本身已经建立同步，内层检查可用 relaxed。
  - 初始化完成后不再修改数据；普通计数器在 join 后读取。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.3.2（atomics）；原书第 243 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 用 mutex 保证只初始化一次；先写数据，再用 release 存入 true，acquire 读到这次 true 后再读数据；之后不再修改数据。
// 对象必须存活到所有调用结束；读取普通初始化计数前，还要先等待可能修改它的线程。
class PublishedValue {
public:
    // 多个线程可以调用 get；它们读到同一个初始化结果。此后的数据不能继续无锁修改。
    int get()
    {
        // acquire 读到 release 写入的 true 后，当前线程能看到那次 store 之前的数据写入。
        if (!ready_.load(std::memory_order_acquire)) {
            std::lock_guard lock{mutex_};

            // 其他线程若已初始化并解锁，这里拿到同一把锁就能看到其写入；内层 load 只检查标记，可用 relaxed。
            if (!ready_.load(std::memory_order_relaxed)) {
                value_ = 42;
                ++initializations_;

                // 先把 value_ 写好，再用 release 把 ready_ 设为 true；不能先通知再写数据。
                ready_.store(true, std::memory_order_release);
            }
        }

        return value_;
    }

    // 先等可能执行初始化的 get 调用结束，并让读取方能看到其写入；本例先 join，再读这个计数。
    int initializations() const { return initializations_; }

private:
    std::mutex mutex_;
    std::atomic<bool> ready_{false};
    int value_ = 0;
    int initializations_ = 0;
};

int main()
{
    // 两个线程使用 published 时它一直存在；等线程结束后才销毁它。
    PublishedValue published;
    int first = 0;
    int second = 0;

    {
        std::jthread worker1{[&] { first = published.get(); }};
        std::jthread worker2{[&] { second = published.get(); }};
    }

    const int count = published.initializations(); // 先 join 等线程结束，再读这个非原子计数。

    assert(first == 42 && second == 42 && count == 1);

    std::cout << "values=" << first << ',' << second << " initializations=" << count << '\n';
}
