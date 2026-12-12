// 对应《A Tour of C++》第 3 版 §18.3.2（atomics）；原书第 243 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

class PublishedValue {
public:
    int get()
    {
        // acquire 读取发布标记，使初始化写入对当前线程可见。
        if (!ready_.load(std::memory_order_acquire)) {
            std::lock_guard lock{mutex_};
            if (!ready_.load(std::memory_order_relaxed)) {
                value_ = 42;
                ++initializations_;
                ready_.store(true, std::memory_order_release);
            }
        }
        return value_; // 发布后保持只读，不能在这里继续无锁修改。
    }
    int initializations() const { return initializations_; }
private:
    std::mutex mutex_;
    std::atomic<bool> ready_{false};
    int value_ = 0;
    int initializations_ = 0;
};
int main()
{
    PublishedValue published;
    int first = 0;
    int second = 0;
    {
        std::jthread worker1{[&] { first = published.get(); }};
        std::jthread worker2{[&] { second = published.get(); }};
    }
    const int count = published.initializations(); // join 后才能读这个普通计数器。
    assert(first == 42 && second == 42 && count == 1);
    std::cout << "values=" << first << ',' << second << " initializations=" << count << '\n';
}
