#include <iostream>
#include <concepts>
#include <type_traits>

template <class T>
concept Integer = std::is_integral_v<T>;
template <class T>
concept SignedInteger = Integer<T> && std::is_signed_v<T>;
template <Integer T> const char *category(T) {
    return "integer";
}
// 复用 Integer 的同一原子来源，再添加 signed 条件。
template <SignedInteger T> const char *category(T) {
    return "signed";
}

int main() {
    std::cout << category(3) << " " << category(3u) << "\n";
}
