#include <iostream>
#include <functional>
#include <memory>
#include <type_traits>
#include <utility>

int main() {
    // 签名决定 const 和左右值调用资格，与捕获状态分开。
#if defined(__cpp_lib_move_only_function) && __cpp_lib_move_only_function >= 202110L
    std::cout << std::boolalpha;
    std::move_only_function<int()> next = [value = std::make_unique<int>(4)] {
        return ++*value;
    };
    const auto &borrowed = next;
    std::cout << next() << " const callable "
              << std::is_invocable_v<decltype(borrowed)> << "\n";

    std::move_only_function<int() const noexcept> inspect =
        [value = std::make_unique<int>(9)]() noexcept {
            return *value;
        };
    const auto &view = inspect;
    std::cout << view() << " noexcept " << noexcept(view()) << "\n";

    std::move_only_function<int() &> on_lvalue = [] {
        return 4;
    };
    std::cout << "& callable " << std::is_invocable_v<decltype(on_lvalue) &> << " "
              << std::is_invocable_v<decltype(on_lvalue) &&> << "\n";

    std::move_only_function<int() &&> on_rvalue = [] {
        return 6;
    };
    std::cout << "&& callable " << std::is_invocable_v<decltype(on_rvalue) &> << " "
              << std::is_invocable_v<decltype(on_rvalue) &&> << "\n";
    std::cout << std::move(on_rvalue)() << " " << std::move(on_rvalue)() << "\n";
#else
    std::cout << "move_only_function unavailable: standard branch not executed\n";
#endif
}
