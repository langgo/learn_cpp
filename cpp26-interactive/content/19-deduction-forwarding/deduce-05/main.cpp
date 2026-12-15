#include <iostream>
#include <type_traits>

template <class T> void inspect(T &&value) {
    std::cout << (std::is_lvalue_reference<T>::value ? "left" : "right") << "\n";
    static_cast<void>(value);
}
template <class T> struct Holder {
    // 此处 T 已由 Holder<int> 确定，不在 set 调用中推导。
    void set(T &&value) {
        std::cout << "fixed " << value << "\n";
    }
};

int main() {
    int value{4};
    inspect(value);
    inspect(5);
    Holder<int> holder;
    holder.set(6);
    auto &&borrowed = value;
    borrowed = 9;
    std::cout << value << "\n";
}
