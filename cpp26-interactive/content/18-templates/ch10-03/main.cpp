#include <iostream>
#include <cstddef>

template <std::size_t N> std::size_t count_of(const int (&)[N]) {
    // 数组引用保留长度，N 由实参的数组类型推导。
    return N;
}

int main() {
    int first[3]{1, 2, 3};
    int second[4]{1, 2, 3, 4};
    std::cout << count_of(first) << " " << count_of(second) << "\n";
}
