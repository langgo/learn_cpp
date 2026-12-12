// 对应《A Tour of C++》§3.4，错误处理；原书第 27 页。
// 来源说明：补充示例：原书错误处理引言没有账户程序，本代码展示专用异常契约。
// 用账户类型约束合法状态，在检测点抛出专用异常，由调用者决定处理。
// 最低所需标准：C++11。
#include <cassert>
#include <iostream>
#include <stdexcept>

// 专用异常类型表示业务失败类别，调用者可按类型处理，无需解析消息文字。
class InsufficientFunds : public std::runtime_error {
public:
    InsufficientFunds() : std::runtime_error{"insufficient funds"} {}
};

class Account {
public:
    // 构造函数保证余额非负；失败时对象构造不完成，不能作为有效账户使用。
    explicit Account(int balance) : balance_{balance} {
        if (balance < 0) { throw std::invalid_argument{"negative balance"}; }
    }
    // 函数同时检查输入前置条件和账户状态；不把余额修改和检查交错进行。
    void withdraw(int amount) {
        if (amount < 0) { throw std::invalid_argument{"negative amount"}; }
        if (amount > balance_) { throw InsufficientFunds{}; }
        // 只有全部检查通过才修改状态；本例的拒绝路径保持原余额。
        balance_ -= amount;
    }
    // 读取不修改状态，也不让异常逃出；noexcept 不是忽略异常的机制。
    int balance() const noexcept { return balance_; }
private:
    int balance_;
};

int main() {
    Account account{20};
    try {
        account.withdraw(30);
    } catch (const InsufficientFunds& error) {
        // 错误在账户内发现，恢复策略留给调用层；按 const 引用捕获避免额外复制。
        std::cout << error.what() << '\n';
    }
    // 验证失败操作没有部分扣款，账户不变式和原状态均得到保持。
    assert(account.balance() == 20);
    std::cout << "balance=" << account.balance() << '\n';
}
