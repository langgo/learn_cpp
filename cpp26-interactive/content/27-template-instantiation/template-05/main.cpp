#include <iostream>
#include <type_traits>

template <class T> T sum(T left, std::type_identity_t<T> right) {
    return left + right;
}
template <class T> T unchanged(std::type_identity_t<T> value) {
    return value;
}

int main() {
    // 第二个参数不参与推导，先由 left 选 double，再转换整数。
    auto result = sum(1.5, 2);
    auto explicit_result = unchanged<int>(7);
    static_assert(std::is_same_v<decltype(result), double>);
    std::cout << result << " " << explicit_result << "\n";
}
