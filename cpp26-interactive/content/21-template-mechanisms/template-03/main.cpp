#include <iostream>

template <class T> struct Kind {
    static const char *name() {
        return "general";
    }
};
template <> struct Kind<int> {
    static const char *name() {
        return "integer";
    }
};
template <class T> struct Kind<T *> {
    static const char *name() {
        return "pointer";
    }
};
template <class T> const char *describe(T) {
    return "value overload";
}
// 这是新的函数模板重载，不是函数模板偏特化。
template <class T> const char *describe(T *) {
    return "pointer overload";
}

int main() {
    int value{7};
    std::cout << Kind<double>::name() << " " << Kind<int>::name() << " "
              << Kind<int *>::name() << "\n";
    std::cout << describe(value) << " " << describe(&value) << "\n";
}
