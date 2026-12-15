#include <exception>
#include <iostream>
#include <optional>
#include <type_traits>

struct LimitError {
    int needed;
};
struct Overflow : LimitError {};
struct ParseError {};

#ifdef __cpp_lib_exception_ptr_cast
template <class Error, class Result> void show_signature(const Result &) {
    if constexpr (std::is_same_v<Result, const Error *>) {
        std::cout << "compat pointer\n";
    } else {
        static_assert(std::is_same_v<Result, std::optional<const Error &>>);
        std::cout << "optional reference\n";
    }
}
#endif

std::optional<int> save_needed(const std::exception_ptr &ticket) {
#ifdef __cpp_lib_exception_ptr_cast
    auto limit = std::exception_ptr_cast<LimitError>(ticket);
    auto parse = std::exception_ptr_cast<ParseError>(ticket);
    show_signature<LimitError>(limit);
    std::cout << std::boolalpha << bool(limit) << ' ' << bool(parse) << '\n';
    if (limit) {
        return limit->needed;
    }
#else
    std::cout << "compat rethrow\n";
    if (ticket) {
        try {
            std::rethrow_exception(ticket);
        } catch (const LimitError &limit) {
            // 旧库路径在处理器内复制整数，避免把异常引用带出去。
            std::cout << "true false\n";
            return limit.needed;
        } catch (const ParseError &) {
            std::cout << "false true\n";
            return std::nullopt;
        } catch (...) {
        }
    }
    std::cout << "false false\n";
#endif
    return std::nullopt;
}

int main() {
    auto ticket = std::make_exception_ptr(Overflow{{6}});
    auto needed = save_needed(ticket);
    ticket = {};
    std::cout << needed.value_or(-1) << '\n';
}
