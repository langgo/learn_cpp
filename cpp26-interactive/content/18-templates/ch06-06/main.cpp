#include <iostream>
#include <array>
#include <type_traits>

// 固定元素数量，由模板参数选择元素类型。
template <typename T> using Triple = std::array<T, 3>;

int main() {
    Triple<int> counts{1, 2, 3};
    Triple<double> weights{0.5, 1.5, 2.5};
    std::cout << std::boolalpha
              << std::is_same_v<Triple<int>, std::array<int, 3>> << " " << counts.size()
              << " " << weights[0] << "\n";
}
