#include <iostream>
#include <type_traits>

struct Sized {
    int size() const {
        return 5;
    }
};

template <class T> void show(const T &value) {
    // 每个模板实例在编译期选择分支，另一分支不为该实例展开。
    if constexpr (std::is_integral_v<T>) {
        std::cout << "integer: " << value << "\n";
    } else {
        // 整数实例丢弃这个分支，不会实例化依赖 T 的成员访问。
        std::cout << "length: " << value.size() << "\n";
    }
}

int main() {
    show(7);
    show(Sized{});
}
