#include <array>
#include <iostream>
#include <memory>
#include <type_traits>

template <class T> using Rows = std::array<T, 2>;
template <class T> struct Storage {
    using type = T;
};
template <class T> struct Storage<T *> {
    using type = std::unique_ptr<T>;
};
// 真正的偏特化位于 Storage，别名仅取出结果类型。
template <class T> using Stored = typename Storage<T>::type;

int main() {
    Rows<int> values{2, 3};
    Stored<int *> owned = std::make_unique<int>(7);
    static_assert(std::is_same<Rows<int>, std::array<int, 2>>::value,
                  "alias names the same type");
    static_assert(std::is_same<Stored<int *>, std::unique_ptr<int>>::value,
                  "helper selects owning pointer");
    std::cout << values.size() << " " << *owned << "\n";
}
