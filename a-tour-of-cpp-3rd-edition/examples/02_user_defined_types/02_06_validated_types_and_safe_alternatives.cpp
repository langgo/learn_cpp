/*
文件：examples/02_user_defined_types/02_06_validated_types_and_safe_alternatives.cpp
示例：票据不变式与值或错误的备选结果
作用：创建编号 42 的票据并标记为已用，拒绝编号 0，再把错误消息存进同一个 variant。
知识点：
  - Ticket 创建成功后编号一定大于零，调用者不能绕过构造检查修改编号。
  - 票据用 ready 和 used 两个项名记录状态。
  - variant 保存票据或字符串；换成字符串时会销毁原票据，原票据的引用随后失效。
背景与标准：
  对应《A Tour of C++》第 3 版 §2.6，原书第 28–28 页。
  教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。
*/

#include <cassert>

import std;

enum class State { ready, used };

// Ticket 保存正编号和使用状态；编号不大于零就创建失败并抛出 invalid_argument。
class Ticket {
public:
    explicit Ticket(int number) : number_{number}
    {
        if (number <= 0) { throw std::invalid_argument{"positive ticket number required"}; }
    }

    void use() { state_ = State::used; }
    int number() const { return number_; }
    State state() const { return state_; }

private:
    int number_;
    State state_{State::ready};
};

int main()
{
    // Ticket 管编号和状态，variant 记录当前放的是 Ticket 还是错误字符串。
    std::variant<Ticket, std::string> result{Ticket{42}};

    // get 让 ticket 直接访问 result 中的票据；result 换成字符串后这个引用就不能再用。
    auto& ticket = std::get<Ticket>(result);
    ticket.use();

    assert(ticket.state() == State::used);

    std::cout << "ticket = " << ticket.number() << ", used = "
              << std::boolalpha << (ticket.state() == State::used) << '\n';

    try {
        const Ticket invalid{0};
        std::cout << invalid.number() << '\n';
        return 1;
    } catch (const std::invalid_argument& error) {
        // 先把错误消息复制进字符串，再让 result 保存它，原 Ticket 随之销毁。
        result = std::string{error.what()};
    }

    std::cout << "error = " << std::get<std::string>(result) << '\n';
}
