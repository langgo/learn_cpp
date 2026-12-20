#include <cstddef>
#include <iostream>
#include <type_traits>

template <std::size_t Index, class... Ts> auto pick(Ts... values) {
    // 下标在编译期选择元素，调用必须提供足够的参数。
    return values...[Index];
}

int main() {
    auto first = pick<0>(7, 2.5, 3);
    auto second = pick<1>(7, 2.5, 3);
    static_assert(std::is_same_v<decltype(first), int>);
    static_assert(std::is_same_v<decltype(second), double>);
    std::cout << first << " " << second << "\n";
}
