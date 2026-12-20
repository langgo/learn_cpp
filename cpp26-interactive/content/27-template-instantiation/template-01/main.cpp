#include <iostream>

template <class T> T twice(T value) {
    return value + value;
}
// 显式实例化定义生成 int 版本；真实工程可放在实现文件。
template int twice<int>(int);
struct Marker {};
template <class T> struct Lazy {
    int read() const {
        return T::missing;
    }
};

int main() {
    std::cout << twice(3) << " " << twice(2.5) << "\n";
    Lazy<Marker> unused;
    static_cast<void>(unused);
    std::cout << "unused member not instantiated\n";
}
