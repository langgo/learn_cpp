#include <concepts>
#include <iostream>
#include <memory>
#include <type_traits>

template <class T>
    requires std::copy_constructible<std::remove_cvref_t<T>>
std::remove_cvref_t<T> backup(T &&source) {
    // 复制实际值类型；具名 source 是左值，这里没有转移所有权。
    using Value = std::remove_cvref_t<T>;
    return Value(source);
}

int main() {
    int value{7};
    auto owner = std::make_unique<int>(4);
    std::cout << backup(value) << '\n';
    // 新引用可以绑定同一对象，不等于复制 unique_ptr 本身。
    std::cout << std::boolalpha << std::copy_constructible<decltype(owner) &> << ' '
              << std::copy_constructible<decltype(owner)> << '\n';
    static_assert(std::is_same_v<std::remove_cvref_t<const volatile int &>, int>);
}
