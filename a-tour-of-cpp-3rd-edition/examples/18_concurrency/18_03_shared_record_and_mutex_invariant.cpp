/*
文件：examples/18_concurrency/18_03_shared_record_and_mutex_invariant.cpp
示例：用同一把锁保护累计值的读写
作用：两个线程各加 100 次，分别加 1 和加 2；等它们结束后，通过加锁的 read 接口检查总数 300。
知识点：
  - 读取旧值、相加和写回都要在锁内完成，才能避免覆盖别人的更新。
  - 读取和修改 total_ 都取得同一把 mutex。
  - 先等两个线程结束，再核对总数；不要求它们按某种顺序交替执行。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.3（Sharing Data）；原书第 241 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// add 和 read 每次都锁住同一 mutex，再修改或读取 total_；所有调用结束前不能销毁对象。
class Record {
public:
    void add(int amount)
    {
        // 读取旧值、相加和写回都在这把锁内完成，别的线程不能在中途更新 total_。
        std::scoped_lock lock{mutex_};
        total_ += amount;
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

    // 离开作用域时已等待两个线程结束，200 次加法都完成后再检查总数。
    const int total = record.read();

    assert(total == 300);

    std::cout << "total=" << total << '\n';
}
