#include <iostream>

template <class T> struct Base {
    T value{7};
    T read() const {
        return value;
    }
};

template <class T> struct Derived : Base<T> {
    T doubled() const {
        // this 的类型依赖 T，成员查找可在对应实例中完成。
        return this->read() * 2;
    }
};

int main() {
    Derived<int> object;
    std::cout << object.doubled() << '\n';
}
