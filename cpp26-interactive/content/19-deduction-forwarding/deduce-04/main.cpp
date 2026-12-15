#include <iostream>
#include <type_traits>

int main() {
    using Left = int &;
    using Right = int &&;
    // 别名组合可以折叠，直接写 int& & 仍是非法声明。
    using First = Left &;
    using Second = Left &&;
    using Third = Right &;
    using Fourth = Right &&;
    static_assert(std::is_same<First, int &>::value, "lvalue plus lvalue");
    static_assert(std::is_same<Second, int &>::value, "lvalue plus rvalue");
    static_assert(std::is_same<Third, int &>::value, "rvalue plus lvalue");
    static_assert(std::is_same<Fourth, int &&>::value, "rvalue plus rvalue");
    int value{2};
    Second borrow = value;
    borrow = 7;
    std::cout << std::boolalpha << std::is_same<Fourth, int &&>::value << " " << value
              << "\n";
}
