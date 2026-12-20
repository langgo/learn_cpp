#include <concepts>
#include <cstddef>
#include <iostream>

template <class T> struct Probe {
    using value_type = T;
    // requires 只检查表达式，成员函数声明本身已足够。
    void clear();
    std::size_t size() const noexcept;
};

template <class T>
concept BufferLike = requires(T value) {
    value.clear();
    typename T::value_type;
    // 复合要求检查结果类型和不抛异常，嵌套要求检查元素约束。
    { value.size() } noexcept -> std::same_as<std::size_t>;
    requires std::integral<typename T::value_type>;
};

int main() {
    std::cout << std::boolalpha;
    std::cout << BufferLike<Probe<int>> << " " << BufferLike<Probe<double>> << " "
              << BufferLike<int> << "\n";
}
