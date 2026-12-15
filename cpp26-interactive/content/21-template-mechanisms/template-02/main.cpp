#include <iostream>
#include <array>
#include <cstddef>
#include <type_traits>

template <class T = int, std::size_t Capacity = 3> struct Buffer {
    std::array<T, Capacity> values{};
};
template <class T = int> T choose(T value = T{7}) {
    return value;
}

int main() {
    // 空 <> 使用默认模板实参，并不是运行时自动选择类型。
    Buffer<> default_buffer;
    Buffer<long, 2> small;
    static_assert(!std::is_same<decltype(default_buffer), decltype(small)>::value,
                  "template arguments identify types");
    std::cout << default_buffer.values.size() << " " << small.values.size() << "\n";
    std::cout << choose() << " " << choose(2.5) << "\n";
}
