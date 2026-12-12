// 对应《A Tour of C++》第三版 §5.1.1；书内第 54 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Account {
public:
    explicit Account(int balance) : balance_{balance} {
        if (balance < 0) { throw std::invalid_argument{"negative balance"}; }
    }
    void withdraw(int amount) {
        // 在修改前检查全部条件，失败时保留原余额。
        if (amount < 0 || amount > balance_) { throw std::out_of_range{"withdraw"}; }
        balance_ -= amount;
    }
    int balance() const noexcept { return balance_; }
private:
    int balance_;
};

int main() {
    Account account{100};
    account.withdraw(30);
    assert(account.balance() == 70);
    std::cout << "balance=" << account.balance() << '\n';
    try { account.withdraw(80); }
    catch (const std::out_of_range&) { std::cout << "withdraw rejected\n"; }
    assert(account.balance() == 70);
}
