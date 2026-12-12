// 对应《A Tour of C++》第 3 版 §15.4.1（variant）；书页 209。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;
enum class ErrorCode { empty };
std::variant<std::string, ErrorCode> compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;
    return ErrorCode::empty;
}
template<typename... Callables>
struct Overloaded : Callables... { using Callables::operator()...; };
template<typename... Callables>
Overloaded(Callables...) -> Overloaded<Callables...>;
struct Expression { int value; };
struct Statement { std::string text; };
struct Declaration { std::string name; };
struct Type { std::string name; };
using Node = std::variant<Expression, Statement, Declaration, Type>;
int main()
{
    std::istringstream input{"hello\n"};
    auto message = compose_message(input);
    assert(std::holds_alternative<std::string>(message));
    std::cout << "message=" << std::get<std::string>(message) << '\n';
    std::istringstream empty_input;
    const auto error = compose_message(empty_input);
    assert(std::holds_alternative<ErrorCode>(error));
    std::cout << "empty input rejected\n";
    Node node{Expression{7}};
    // 自定义 Overloaded 合并 lambda 重载；它不是标准库类型。
    auto check = Overloaded{
        [](const Expression& value) { std::cout << "expression=" << value.value << '\n'; },
        [](const Statement& value) { std::cout << "statement=" << value.text << '\n'; },
        [](const Declaration& value) { std::cout << "declaration=" << value.name << '\n'; },
        [](const Type& value) { std::cout << "type=" << value.name << '\n'; }};
    std::visit(check, node);
    node = Declaration{"answer"};
    std::visit(check, node);
    try {
        static_cast<void>(std::get<Statement>(node));
        return 1;
    } catch (const std::bad_variant_access&) {
        std::cout << "wrong alternative caught\n";
    }
}
