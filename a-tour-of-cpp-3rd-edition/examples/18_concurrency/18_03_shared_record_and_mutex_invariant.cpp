// 对应《A Tour of C++》第 3 版 §18.3（Sharing Data）；原书第 241 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

class Record {
public:
    void add(int amount)
    {
        std::scoped_lock lock{mutex_};
        total_ += amount; // 对共享数据的全部访问都由同一把锁保护。
    }
    int read() const
    {
        std::scoped_lock lock{mutex_};
        return total_;
    }
private:
    mutable std::mutex mutex_;
    int total_ = 0;
};
int main()
{
    Record record;
    {
        std::jthread first{[&] { for (int i = 0; i < 100; ++i) record.add(1); }};
        std::jthread second{[&] { for (int i = 0; i < 100; ++i) record.add(2); }};
    }
    const int total = record.read();
    assert(total == 300);
    std::cout << "total=" << total << '\n';
}
