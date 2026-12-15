#include <array>
#include <cstddef>
#include <iostream>

template <class T> std::size_t read_size(const T &value) {
    return value.size();
}

template <class T>
concept CanCall = requires(const T &value) {
    // 此处显式返回类型已知，不为检查调用而实例化函数体。
    read_size(value);
};

int main() {
    std::array<int, 2> values{1, 2};
    std::cout << std::boolalpha << CanCall<int> << ' '
              << CanCall<decltype(values)> << '\n';
    std::cout << read_size(values) << '\n';
}
