/*
文件：examples/05_classes/05_01_01_class_interface_and_domain_rules.cpp
示例：账户接口与余额不变式
作用：从余额 100 中取出 30，再拒绝超过剩余余额的取款，确认失败后余额仍为 70。
知识点：
  - Account 创建时拒绝负余额，后续只能通过公开函数改余额。
  - 取款先查金额再减余额，检查失败不会改变原余额。
  - const 查询只读取对象；explicit 阻止整数自动转换成账户。
背景与标准：
  对应《A Tour of C++》第三版 §5.1.1；书内第 54 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。
*/

#include <cassert>

import std;

// Account 不接受负余额，调用者只能通过公开操作取款，余额一直不小于零。
class Account {
public:
    explicit Account(int balance) : balance_{balance} {
        if (balance < 0) { throw std::invalid_argument{"negative balance"}; }
    }

    // amount 必须位于 [0, balance()]；越界抛出 out_of_range，失败时余额保持不变。
    void withdraw(int amount) {
        // 全部条件通过后才写入余额。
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
