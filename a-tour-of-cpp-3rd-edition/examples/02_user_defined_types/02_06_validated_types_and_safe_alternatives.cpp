// 对应《A Tour of C++》第 3 版 §2.6，原书第 28–28 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；教学重点见本节文档。

#include <cassert>
import std;

enum class State { ready, used };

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
    // 相关状态隐藏在类中，备选类型由 variant 跟踪。
    std::variant<Ticket, std::string> result{Ticket{42}};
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
        result = std::string{error.what()};
    }
    std::cout << "error = " << std::get<std::string>(result) << '\n';
}
