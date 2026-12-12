// 对应《A Tour of C++》第 3 版 §15.4.3（any）；书页 211。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
std::any compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;
    return 42; // any 返回另一种类型，无需预先列出候选。
}
int main()
{
    std::istringstream input{"hello\n"};
    std::any message = compose_message(input);
    // 指针形式失败时返回 nullptr；引用形式失败时抛异常。
    if (auto* text = std::any_cast<std::string>(&message)) {
        *text += "!";
        std::cout << *text << '\n';
    }
    assert(std::any_cast<int>(&message) == nullptr);
    try {
        static_cast<void>(std::any_cast<int>(message));
        return 1;
    } catch (const std::bad_any_cast&) {
        std::cout << "wrong type caught\n";
    }
    std::istringstream empty_input;
    message = compose_message(empty_input);
    assert(std::any_cast<int>(message) == 42);
    message.reset();
    std::cout << "empty=" << !message.has_value() << '\n';
}
