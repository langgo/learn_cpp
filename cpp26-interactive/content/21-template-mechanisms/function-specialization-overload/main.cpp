#include <iostream>

template <class T> const char *describe(T) {
    return "primary";
}
// 这个全特化属于上面的 describe(T) 主模板。
template <> const char *describe<int *>(int *) {
    return "specialized primary";
}
template <class T> const char *describe(T *) {
    return "pointer overload";
}

int main() {
    int value{7};
    std::cout << describe(&value) << '\n';
    std::cout << describe<int *>(&value) << '\n';
}
