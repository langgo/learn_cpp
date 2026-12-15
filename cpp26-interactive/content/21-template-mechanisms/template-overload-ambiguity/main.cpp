#include <iostream>

template <class T> const char *choose(T, int) {
    return "left flexible";
}
template <class T> const char *choose(int, T) {
    return "right flexible";
}

int main() {
    // 两次调用分别有一个候选不需要把 double 转换为 int。
    std::cout << choose(1.5, 1) << '\n';
    std::cout << choose(1, 1.5) << '\n';
}
