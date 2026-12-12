// 对应《A Tour of C++》第 3 版 §18.3.1（mutexes and Locks）；原书第 241 页。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++20；默认按 C++23 验证。

#include <cassert>
import std;

struct Account {
    std::mutex mutex;
    int balance;
};
void transfer(Account& source, Account& destination, int amount)
{
    assert(&source != &destination); // 同一互斥量不能重复传入 scoped_lock。
    std::scoped_lock lock{source.mutex, destination.mutex};
    source.balance -= amount;
    destination.balance += amount;
}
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
        // 交叉转账共同使用多锁算法，避免相反加锁顺序导致死锁。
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
    assert(first.balance == 110 && second.balance == 90);
    assert(result1 == 42 && result2 == 42);
    std::cout << "balances=" << first.balance << ',' << second.balance
              << " readers=" << result1 << ',' << result2 << '\n';
}
