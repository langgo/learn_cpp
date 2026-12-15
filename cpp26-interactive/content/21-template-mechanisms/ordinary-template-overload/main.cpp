#include <iostream>

const char *log_label(long) {
    return "ordinary";
}

template <class T> const char *log_label(T) {
    return "template";
}

int main() {
    // 先比较转换，再区分普通重载与模板实例。
    std::cout << log_label(1) << '\n';
    std::cout << log_label(1L) << '\n';
    std::cout << log_label<>(1L) << '\n';
}
