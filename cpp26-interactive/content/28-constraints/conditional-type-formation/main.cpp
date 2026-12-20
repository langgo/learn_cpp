#include <iostream>
#include <type_traits>
#include <vector>

template <class T, class = void> struct ItemType {
    using type = T;
};

// 只有 value_type 能形成类型时，该偏特化才匹配。
template <class T> struct ItemType<T, std::void_t<typename T::value_type>> {
    using type = typename T::value_type;
};

template <class T> using Item = typename ItemType<T>::type;

int main() {
    Item<std::vector<int>> first = 1;
    Item<int> second = 2;
    static_assert(std::is_same_v<decltype(first), int>);
    std::cout << first + second << '\n';
}
