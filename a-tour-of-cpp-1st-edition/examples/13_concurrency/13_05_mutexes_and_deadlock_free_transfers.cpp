// 对应《A Tour of C++》§13.5（Sharing Data）；原书第 144 页。
// 互斥量保护余额，多锁获取避免反向转账时死锁；结果不依赖调度顺序。

#include <cassert>
#include <future>
#include <iostream>
#include <mutex>

struct Account {
    explicit Account(int initial) : balance{initial} {}
    // 约定本账户的 mutex 保护 balance；所有并发读写都必须遵守这个约定。
    int balance;
    std::mutex mutex;
};

void transfer(Account& source, Account& target, int amount)
{
    // 不能把同一个账户的互斥量传给多锁算法两次；示例只接受非负转移量。
    assert(&source != &target && amount >= 0);
    // defer_lock 只建立锁管理对象，此刻尚未获取互斥量。
    std::unique_lock<std::mutex> source_lock{source.mutex, std::defer_lock};
    std::unique_lock<std::mutex> target_lock{target.mutex, std::defer_lock};
    // std::lock 用避免死锁的算法获取两个锁，不是按两个账户的传入顺序逐个阻塞。
    // 它不承诺原子地同时获取全部锁，也不承诺公平性。
    std::lock(source_lock, target_lock);
    // 两个余额都在各自锁的保护下修改，其他转账任务不能观察到一半完成的转移。
    // unique_lock 离开作用域时释放锁，异常退出也按作用域清理。
    source.balance -= amount;
    target.balance += amount;
}

int main()
{
    Account first{100};
    Account second{50};
    // 两个 lambda 借用同一组账户；账户必须活到所有任务结束，共享状态由上面的锁同步。
    // 这里明确使用 async 策略启动线程；async 并不会替代对账户余额的加锁。
    auto forward = std::async(std::launch::async, [&] { transfer(first, second, 20); });
    auto backward = std::async(std::launch::async, [&] { transfer(second, first, 10); });
    // 等待两个 future 后再直接读余额；任务完成与等待成功形成读取结果所需的同步。
    forward.get();
    backward.get();
    // 任务结束后检查结果，不依赖两次转账的执行顺序。
    // 每次转账保持总额 150；两次固定金额转移的最终余额与先后顺序无关。
    assert(first.balance == 90 && second.balance == 60);
    std::cout << "balances=" << first.balance << ',' << second.balance
              << " total=" << first.balance + second.balance << '\n';
}
