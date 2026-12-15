#include <iostream>
#include <type_traits>

auto trailing(int value) -> int {
    return value;
}
auto copied(int &value) {
    return value;
}
decltype(auto) referred(int &value) {
    // 括号使返回表达式按左值推导；被引用对象由调用方拥有。
    return (value);
}

int main() {
    int original{8};
    auto copy = copied(original);
    copy = 10;
    decltype(auto) alias = referred(original);
    alias = 12;
    // copy 是独立值，alias 引用调用方仍存活的对象。
    std::cout << "copy: " << copy << " original: " << original << "\n";
    std::cout << "trailing: " << trailing(original) << "\n";
    std::cout << std::boolalpha
              << "value: " << std::is_same<decltype(copied(original)), int>::value
              << " reference: "
              << std::is_same<decltype(referred(original)), int &>::value << "\n";
}
