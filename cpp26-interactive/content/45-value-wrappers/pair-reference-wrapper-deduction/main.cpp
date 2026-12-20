#include <functional>
#include <iostream>
#include <type_traits>
#include <utility>

int main() {
    int n = 0;
    // CTAD 保留包装器，make_pair 会将它展开为引用。
    std::pair owned{n, 1.0};
    std::pair wrapped{std::ref(n), 1.0};
    auto borrowed = std::make_pair(std::ref(n), 1.0);
    static_assert(std::is_same_v<decltype(owned.first), int>);
    static_assert(std::is_same_v<decltype(wrapped.first), std::reference_wrapper<int>>);
    static_assert(std::is_same_v<decltype(borrowed.first), int &>);
    borrowed.first = 7;
    wrapped.first.get() = 8;
    std::cout << n << ' ' << owned.first << ' ' << borrowed.first << '\n';
}
