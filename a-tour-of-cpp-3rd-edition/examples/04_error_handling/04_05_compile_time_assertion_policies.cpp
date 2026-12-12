// 对应《A Tour of C++》第三版 §4.5；书内第 48 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17。。
#include <cassert>
import std;

enum class ErrorAction { ignore, throwing, terminating, logging };
enum class ErrorCode { range_error, length_error };
constexpr ErrorAction kDefaultAction = ErrorAction::throwing;

const char* error_name(ErrorCode error) {
    return error == ErrorCode::range_error ? "range error" : "length error";
}
class ExpectError : public std::runtime_error {
public:
    explicit ExpectError(ErrorCode code) : std::runtime_error{error_name(code)}, code_{code} {}
    ErrorCode code() const noexcept { return code_; }
private:
    ErrorCode code_;
};

template<ErrorAction action = kDefaultAction, class Condition>
void expect(Condition condition, ErrorCode code) {
    if constexpr (action != ErrorAction::ignore) {
        // 条件延迟执行；ignore 策略连条件本身都不求值。
        if (!condition()) {
            if constexpr (action == ErrorAction::throwing) throw ExpectError{code};
            if constexpr (action == ErrorAction::terminating) std::terminate();
            if constexpr (action == ErrorAction::logging) std::cout << "logged " << static_cast<int>(code) << ' ' << error_name(code) << '\n';
        }
    }
}

int main() {
    int evaluations = 0;
    const auto false_condition = [&evaluations] { ++evaluations; return false; };
    expect<ErrorAction::ignore>(false_condition, ErrorCode::range_error);
    assert(evaluations == 0);
    std::cout << "ignored evaluations=" << evaluations << '\n';
    expect<ErrorAction::logging>(false_condition, ErrorCode::range_error);
    try { expect(false_condition, ErrorCode::length_error); }
    catch (const ExpectError& error) {
        assert(error.code() == ErrorCode::length_error);
        std::cout << "thrown " << error.what() << '\n';
    }
    expect<ErrorAction::terminating>([] { return true; }, ErrorCode::range_error);
    assert(evaluations == 2);
    std::cout << "evaluations=" << evaluations << '\n';
    std::array<int, 2> values{4, 9};
    int index = 1;
    expect([index, &values] { return index >= 0 && static_cast<std::size_t>(index) < values.size(); }, ErrorCode::range_error);
    std::cout << "checked element=" << values[static_cast<std::size_t>(index)] << '\n';
}
