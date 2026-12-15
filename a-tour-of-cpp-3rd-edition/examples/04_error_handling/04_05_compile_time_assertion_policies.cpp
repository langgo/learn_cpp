// 文件：examples/04_error_handling/04_05_compile_time_assertion_policies.cpp
// 主题：检查条件不成立时，选择如何处理。
// 四种处理方式：ignore 不检查；logging 打印后返回；throwing 抛异常；terminating 终止程序。
// “编译期选择”指处理方式在编译时确定；条件本身通常在运行时检查。
//
// 建议阅读顺序：
// 1. 先看 main 最后的数组下标检查：检查通过，才读取元素。
// 2. 再看 expect：调用条件函数，条件为 false 时执行所选动作。
// 3. 最后看 main 前半部分：比较不同动作，并统计条件函数调用了几次。
// error_name 和 ExpectError 只负责提供错误信息，可以稍后再看。
//
// 对应《A Tour of C++》第三版 §4.5；书内第 48 页。
// 教程运行补充：保留原书的检查意图，增加异常类、调用计数及运行输出。
// 原书片段与补充差异见 docs/04-error-handling.md。
// 最低标准：C++23（import std）；不含模块导入时的运行补充最低标准为 C++17。

#include <cassert>

import std;

// action 回答“检查失败怎么办”；code 回答“发生了什么错误”。
enum class ErrorAction { ignore, throwing, terminating, logging };

enum class ErrorCode { range_error, length_error };

// 调用 expect(...) 时不写 <...>，默认选择抛异常。
constexpr ErrorAction kDefaultAction = ErrorAction::throwing;

// 辅助函数：把本例的两个错误码转换成可打印的文字。
const char* error_name(ErrorCode error) {
    return error == ErrorCode::range_error ? "range error" : "length error";
}

// 辅助异常类：what() 提供文字说明，code() 提供错误码。
// 这部分是教程补充；原书直接抛出枚举错误码。
class ExpectError : public std::runtime_error {
public:
    explicit ExpectError(ErrorCode code) : std::runtime_error{error_name(code)}, code_{code} {}

    ErrorCode code() const noexcept { return code_; }

private:
    ErrorCode code_;
};

// expect 接收两个参数：condition 是一个可调用的检查函数，code 是失败时的错误码。
// 传入函数而非已经算好的 bool，才能让 ignore 连条件计算也省掉。
// 模板参数 action 用 <...> 指定；Condition 类型由传入的 lambda 自动推导。
// 例如 expect<ErrorAction::logging>(条件函数, 错误码) 选择打印日志。
template<ErrorAction action = kDefaultAction, class Condition>
void expect(Condition condition, ErrorCode code) {
    if constexpr (action != ErrorAction::ignore) {
        // if constexpr（C++17）按模板参数选择代码；ignore 版本不调用 condition。
        // 注意：构造和传递 condition 参数仍会发生，只省掉函数体的执行。
        // condition() 在这里执行检查：true 正常返回，false 才处理失败。
        if (!condition()) {
            // 下面三个 if constexpr 根据 action 选择一种动作。
            // 抛异常会离开函数；terminate 会终止程序；打印日志后正常返回。
            if constexpr (action == ErrorAction::throwing) throw ExpectError{code};
            if constexpr (action == ErrorAction::terminating) std::terminate();
            if constexpr (action == ErrorAction::logging) std::cout << "logged " << static_cast<int>(code) << ' ' << error_name(code) << '\n';
        }
    }
}

int main() {
    int evaluations = 0;

    // 以下计数只是为了展示“有没有执行条件函数”，不是实际业务检查。
    // [&evaluations] 借用计数变量；每次调用 lambda 加一，然后返回 false。
    // 创建或复制这个 lambda 不会执行它的函数体。
    const auto false_condition = [&evaluations] { ++evaluations; return false; };
    // 第一次：选择 ignore，不调用 false_condition，所以计数仍为 0。
    expect<ErrorAction::ignore>(false_condition, ErrorCode::range_error);
    assert(evaluations == 0);
    std::cout << "ignore evaluations=" << evaluations << '\n';
    std::cout << std::endl;

    // 第二次：选择 logging，调用条件后得到 false，打印错误；计数变为 1。
    expect<ErrorAction::logging>(false_condition, ErrorCode::range_error);
    std::cout << "logging evaluations=" << evaluations << '\n';
    std::cout << std::endl;

    // 第三次：省略 <...>，使用默认 throwing；计数变为 2，异常由 catch 接住。
    try { expect(false_condition, ErrorCode::length_error); }
    catch (const ExpectError& error) {
        assert(error.code() == ErrorCode::length_error);
        std::cout << "thrown " << error.what() << '\n';
    }
    std::cout << "throwing evaluations=" << evaluations << '\n';
    std::cout << std::endl;

    // 第四次：选择 terminating，但条件返回 true，检查通过，所以不会终止程序。
    // 这个 lambda 没有修改 evaluations；计数仍为 2。
    expect<ErrorAction::terminating>([] { return true; }, ErrorCode::range_error);
    assert(evaluations == 2);
    std::cout << "evaluations=" << evaluations << '\n';
    std::cout << std::endl;

    // 实际用途：读取数组元素之前，先检查下标范围。
    std::array<int, 2> values{4, 9};
    int index = 1;

    // [index, &values] 复制下标、借用数组；lambda 调用时才计算范围条件。
    // && 先检查 index >= 0；满足后才转成 size_t，与数组大小比较。
    // 当前 index 为 1，检查通过，下面读取 values[1] 得到 9。
    // 若下标无效，默认 throwing 会抛异常，阻止后面的读取（这里没有 catch）。
    // 若改成 logging 或 ignore，失败后仍会继续读取，不能保证下标安全。
    expect([index, &values] { return index >= 0 && static_cast<std::size_t>(index) < values.size(); }, ErrorCode::range_error);

    std::cout << "checked element=" << values[static_cast<std::size_t>(index)] << '\n';
}
