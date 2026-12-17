/*
文件：examples/15_pointers_and_value_containers/15_04_01_variant_tag_checks_and_visitation.cpp
示例：用 variant 返回消息或错误，并处理不同类型的语法节点
作用：分别从非空和空输入得到消息和错误码，再处理表达式与声明节点，并检查取错类型时的异常。
知识点：
  - variant 既保存结果，也记住当前的活动类型，不必另存可能与结果不一致的标签。
  - visit 把当前值交给对应的函数处理；这些函数要能处理 variant 中的每一种类型。
  - get<T> 与活动类型不符时抛 bad_variant_access。
背景与标准：
  对应《A Tour of C++》第 3 版 §15.4.1（variant）；书页 209。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。
*/

#include <cassert>

import std;

enum class ErrorCode { empty };

// 从传入的流读取一行；读到非空字符串就返回它，否则返回 ErrorCode::empty。
// 返回的 variant 持有自己的数据；如果流设置为在读取失败时抛异常，这个函数也可能抛异常。
std::variant<std::string, ErrorCode> compose_message(std::istream& input)
{
    std::string message;
    if (std::getline(input, message) && !message.empty()) return message;

    // ErrorCode::empty 是正常保存的错误码，不是 variant 因异常丢失当前值的状态。
    return ErrorCode::empty;
}

// 继承多个可调用对象，把它们的 operator() 放在一起，组成不同参数类型的重载。
// 这些可调用对象的类型必须能被继承；用于 visit 时，它们要能处理所有候选类型。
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

    // 四个 lambda 分别接收四种节点，使 visit 能调用对应重载。
    auto check = Overloaded{
        [](const Expression& value) { std::cout << "expression=" << value.value << '\n'; },
        [](const Statement& value) { std::cout << "statement=" << value.text << '\n'; },
        [](const Declaration& value) { std::cout << "declaration=" << value.name << '\n'; },
        [](const Type& value) { std::cout << "type=" << value.name << '\n'; }};

    // 先处理 Expression，再把 node 赋值为 Declaration；variant 自动销毁旧值并创建新值。
    std::visit(check, node);
    node = Declaration{"answer"};
    std::visit(check, node);
    try {
        // node 此时持有 Declaration，用错误的类型调用 get 会抛异常。
        static_cast<void>(std::get<Statement>(node));
        return 1;
    } catch (const std::bad_variant_access&) {
        std::cout << "wrong alternative caught\n";
    }
}
