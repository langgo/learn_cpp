/*
文件：examples/18_concurrency/18_03_01_multi_mutex_transfer_and_shared_reading.cpp
示例：锁住两个账户完成转账，让多个读者共享读锁
作用：两个线程执行反向转账，再让两个读者读取 Catalog 中的 42；等线程结束后检查余额 110、90 和读值。
知识点：
  - scoped_lock 同时取得两把锁，扣款和入账都在锁内完成。
  - shared_mutex 允许多个读者一起读；写者要取得独占锁。
  - join 后才直接读取余额和结果，不能假定哪次转账先执行。
背景与标准：
  对应《A Tour of C++》第 3 版 §18.3.1（mutexes and Locks）；原书第 241 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。
*/

#include <cassert>

import std;

// 多个线程读写 balance 时都要锁住本账户的 mutex；等线程全部结束、不再有并发访问时才可直接读取。
struct Account {
    std::mutex mutex;
    int balance;
};

// source 和 destination 必须是两个不同的有效账户；同时锁住两边，再完成扣款和入账。
// 调用者要保证扣款后和入账后的余额都不超出 int 范围。
void transfer(Account& source, Account& destination, int amount)
{
    assert(&source != &destination); // 不能把同一把 mutex 重复传给 scoped_lock。

    std::scoped_lock lock{source.mutex, destination.mutex};

    // 两把锁都仍被持有；其他同样加锁的转账不会读到只扣款、未入账的余额。
    source.balance -= amount;
    destination.balance += amount;
}

// set 和 read 都锁住同一 shared_mutex；写入时只能有一个线程，读取时可以有多个线程一起持锁。
class Catalog {
public:
    void set(int value) { std::unique_lock lock{mutex_}; value_ = value; }

    int read() const { std::shared_lock lock{mutex_}; return value_; }

private:
    mutable std::shared_mutex mutex_;
    int value_ = 0;
};

int main()
{
    Account first{{}, 100};
    Account second{{}, 100};
    {
        // 两个反向转账都用 scoped_lock 一起取锁，避免双方各持一把锁、再互相等待。
        std::jthread worker1{[&] { transfer(first, second, 10); }};
        std::jthread worker2{[&] { transfer(second, first, 20); }};
    }

    Catalog catalog;
    catalog.set(42);
    int result1 = 0;
    int result2 = 0;
    {
        std::jthread reader1{[&] { result1 = catalog.read(); }};
        std::jthread reader2{[&] { result2 = catalog.read(); }};
    }

    // 转账线程和读取线程都已结束；只检查最终余额和读值，不假定哪次转账先拿到锁。
    assert(first.balance == 110 && second.balance == 90);
    assert(result1 == 42 && result2 == 42);

    std::cout << "balances=" << first.balance << ',' << second.balance
              << " readers=" << result1 << ',' << result2 << '\n';
}
