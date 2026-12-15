#include <iostream>
#include <thread>
#include <mutex>

struct Account {
    int balance;
    std::mutex mutex;
    explicit Account(int value) : balance(value) {
    }
};
void transfer(Account &source, Account &target, int amount) {
    if (&source == &target)
        return;
    std::scoped_lock lock(source.mutex,
                          target.mutex); // 构造成功后持有两把锁，保护整笔事务。
    source.balance -= amount;
    target.balance += amount;
}

int main() {
    Account left{100}, right{100};
    std::jthread first([&] {
        transfer(left, right, 10);
    });
    std::jthread second([&] {
        transfer(right, left, 20);
    });
    first.join();
    second.join();
    {
        std::scoped_lock lock(left.mutex, right.mutex);
        std::cout << left.balance << " " << right.balance << " "
                  << left.balance + right.balance << "\n";
    }
    {
        std::lock_guard<std::mutex> lock(left.mutex);
        std::cout << left.balance << "\n";
    }
}
