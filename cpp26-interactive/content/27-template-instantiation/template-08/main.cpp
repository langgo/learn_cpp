#include <array>
#include <iostream>

template <class T> auto inspect(const T &value) -> decltype(value.size(), bool{}) {
    return true;
}
bool inspect(...) {
    return false;
}
template <class T> int fragile(const T &value) {
    // 选中此重载后才实例化函数体，函数体出错时编译失败。
    return static_cast<int>(value.size());
}
int fragile(...) {
    return 0;
}

int main() {
    std::array<int, 2> values{2, 3};
    std::cout << std::boolalpha << inspect(values) << " " << inspect(7) << "\n";
    std::cout << fragile(values) << "\n";
}
