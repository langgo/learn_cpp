#include <array>
#include <concepts>
#include <cstddef>
#include <iostream>

template <class T>
concept HasElement = requires { typename T::value_type; };
template <class T> struct ElementWidth {
    static constexpr std::size_t bytes = sizeof(typename T::value_type);
};
template <class T>
concept WideElement = HasElement<T> && (ElementWidth<T>::bytes >= sizeof(int));
template <class T>
concept Number = std::integral<T> || std::floating_point<T>;
template <Number T>
    requires(!std::same_as<T, bool>)
T twice(T value) {
    return value + value;
}

int main() {
    // int 没有 value_type，左侧条件失败后跳过右侧的辅助类实例化。
    std::cout << std::boolalpha << WideElement<std::array<int, 2>> << " "
              << WideElement<int> << "\n";
    std::cout << twice(3) << " " << twice(2.5) << "\n";
}
