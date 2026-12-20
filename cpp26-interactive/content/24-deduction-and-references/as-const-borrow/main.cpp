#include <iostream>
#include <type_traits>
#include <utility>

int main() {
    int value{4};
    // 创建只读引用，原整数仍由 main 持有。
    auto &readonly = std::as_const(value);
    static_assert(std::is_same_v<decltype(readonly), const int &>);
    std::cout << std::boolalpha << (&readonly == &value) << ' ' << readonly << '\n';

    value = 9;
    std::cout << readonly << '\n';

    // named 的声明含 &&，但使用名字的表达式仍是左值。
    int &&named = 12;
    auto &named_view = std::as_const(named);
    static_assert(std::is_same_v<decltype(named_view), const int &>);
    std::cout << named_view << '\n';
}
