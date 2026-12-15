#include <iostream>
#include <type_traits>

int &borrow(int &value) {
    return value;
}
auto copied(int &value) {
    return borrow(value);
}
// 返回调用方提供的整数，绝不返回局部变量的引用。
decltype(auto) preserved(int &value) {
    return borrow(value);
}

int main() {
    int value{3};
    decltype(value) independent = value;
    decltype((value)) alias = value;
    alias = 5;
    auto copy = copied(value);
    decltype(auto) kept = preserved(value);
    kept = 8;
    std::cout << independent << " " << copy << " " << value << "\n";
    static_assert(std::is_same<decltype(kept), int &>::value,
                  "return reference is preserved");
}
